import 'dart:async';

import 'package:material_ui/material_ui.dart';
import 'package:flutter/services.dart';

import 'services/bluetooth_service.dart';
import 'services/door_history_service.dart';

void main() => runApp(const MyApp());

const blue = Color(0xFF2563EB);
const ink = Color(0xFF172033);
const muted = Color(0xFF64748B);
const green = Color(0xFF15803D);
const red = Color(0xFFB91C1C);

class MyApp extends StatelessWidget {
  const MyApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      debugShowCheckedModeBanner: false,
      title: 'Smart Home',
      theme: ThemeData(
        useMaterial3: true,
        colorScheme: ColorScheme.fromSeed(seedColor: blue),
        scaffoldBackgroundColor: const Color(0xFFF1F5F9),
      ),
      home: const DashboardPage(),
    );
  }
}

class _TerminalEntry {
  const _TerminalEntry(this.time, this.direction, this.message);

  final DateTime time;
  final String direction;
  final String message;
}

class DashboardPage extends StatefulWidget {
  const DashboardPage({super.key});

  @override
  State<DashboardPage> createState() => _DashboardPageState();
}

class _DashboardPageState extends State<DashboardPage> {
  final _bluetooth = BluetoothService();
  final _terminalInput = TextEditingController();
  final List<_TerminalEntry> _terminalLog = [];
  int _selectedTab = 0;
  bool _showTemperatureMessages = true;
  bool _sendingRawCommand = false;
  static const _terminalCapacity = 500;
  final _historyStorage = DoorHistoryService();
  bool _historyReady = false;
  bool _historyLoading = true;
  bool _historySaving = false;
  String? _historyError;
  Future<void> _historyWriteQueue = Future<void>.value();
  int _historyWriteVersion = 0;
  StreamSubscription<BluetoothEvent>? _subscription;
  bool _connected = false;
  bool _busy = false;
  String? _deviceName;
  int? _confirmedLimit;
  bool _boardAlarm = false;
  bool _alarmKnown = false;
  final Map<String, String> _pending = {};
  final Map<String, Timer> _timeouts = {};
  final List<DoorEvent> _demoHistory = [];
  bool get _active => _demo || _connected;
  List<DoorEvent> get _visibleHistory => _demo ? _demoHistory : _doorHistory;

  @override
  void initState() {
    super.initState();
    unawaited(_loadHistory());
    _subscription = _bluetooth.events.listen(
      _onEvent,
      onError: (Object error) {
        if (!mounted) return;
        _notice('Bluetooth event error: $error');
        unawaited(_disconnect());
      },
    );
  }

  @override
  void dispose() {
    _terminalInput.dispose();
    _subscription?.cancel();
    _clearPending();
    if (_connected || _busy) {
      unawaited(_bluetooth.disconnect().catchError((Object _) {}));
    }
    super.dispose();
  }

  Future<void> _loadHistory() async {
    if (_historyReady) return;
    try {
      final events = await _historyStorage.load();
      if (!mounted) return;
      setState(() {
        _doorHistory
          ..clear()
          ..addAll(events);
        _historyReady = true;
        _historyLoading = false;
        _historyError = null;
      });
    } catch (_) {
      if (!mounted) return;
      setState(() {
        _historyLoading = false;
        _historyError =
            'Could not load saved history. Retry before connecting.';
      });
    }
  }

  void _retryLoadHistory() {
    if (_historyLoading || _historyReady) return;
    setState(() {
      _historyLoading = true;
      _historyError = null;
    });
    unawaited(_loadHistory());
  }

  // Serialize writes so a slower older write cannot overwrite newer events.
  void _persistHistory() {
    if (!_historyReady) return;
    final snapshot = List<DoorEvent>.of(_doorHistory);
    final version = ++_historyWriteVersion;
    if (mounted) {
      setState(() {
        _historySaving = true;
        _historyError = null;
      });
    }
    _historyWriteQueue = _historyWriteQueue.then<void>((_) async {
      String? error;
      try {
        await _historyStorage.save(snapshot);
      } catch (_) {
        error = 'Could not save history. Retry to keep these events.';
      }
      if (!mounted || version != _historyWriteVersion) return;
      setState(() {
        _historySaving = false;
        _historyError = error;
      });
    });
  }

  void _log(String direction, String message) {
    if (!mounted) return;
    setState(() {
      _terminalLog.insert(
        0,
        _TerminalEntry(DateTime.now(), direction, message),
      );
      if (_terminalLog.length > _terminalCapacity) {
        _terminalLog.removeLast();
      }
    });
  }

  Future<void> _writeLine(String line) async {
    // TX indicates an attempted write, not an acknowledgment from the board.
    _log('TX', line);
    await _bluetooth.sendLine(line);
  }

  void _notice(String text) {
    if (!mounted) return;
    if (!_demo) _log('SYS', text);
    ScaffoldMessenger.of(context).showSnackBar(SnackBar(content: Text(text)));
  }

  String _errorText(Object error) => error is PlatformException
      ? error.message ?? error.code
      : error.toString();

  void _clearPending() {
    for (final timer in _timeouts.values) {
      timer.cancel();
    }
    _timeouts.clear();
    _pending.clear();
  }

  void _clearReading() {
    _clearPending();
    _lampOn = null;
    _plugOn = null;
    _doorOpen = null;
    _temperature = null;
    _updatedAt = null;
    _boardAlarm = false;
    _alarmKnown = false;
    _confirmedLimit = null;
  }

  Future<void> _chooseDevice() async {
    if (_busy || _connected || _demo || !_historyReady) return;
    setState(() => _busy = true);
    try {
      if (!await _bluetooth.requestPermission()) {
        _notice('Allow Nearby devices permission in Android settings.');
        return;
      }
      final devices = await _bluetooth.getPairedDevices();
      if (!mounted) return;
      if (devices.isEmpty) {
        _notice(
          'No paired devices. Pair the HC-05 in Android Bluetooth settings first.',
        );
        return;
      }
      final selected = await showDialog<PairedBluetoothDevice>(
        context: context,
        builder: (dialogContext) => SimpleDialog(
          title: const Text('Select paired Bluetooth device'),
          children: [
            for (final device in devices)
              SimpleDialogOption(
                onPressed: () => Navigator.pop(dialogContext, device),
                child: ListTile(
                  contentPadding: EdgeInsets.zero,
                  leading: const Icon(Icons.bluetooth),
                  title: Text(device.name),
                  subtitle: Text(device.address),
                ),
              ),
          ],
        ),
      );
      if (selected == null || !mounted) return;
      setState(() {
        _clearReading();
        _deviceName = selected.name;
      });
      await _bluetooth.connect(selected.address);
      if (!mounted) {
        await _bluetooth.disconnect();
        return;
      }
      setState(() => _connected = true);
      _log('SYS', 'Connected to ${selected.name}');
      await _refreshStatus();
    } catch (error) {
      _notice(_errorText(error));
      if (mounted) {
        setState(() {
          _connected = false;
          _deviceName = null;
          _clearReading();
        });
      }
    } finally {
      if (mounted) setState(() => _busy = false);
    }
  }

  Future<void> _disconnect() async {
    if (_connected) _log('SYS', 'Disconnect requested');
    if (mounted) {
      setState(() {
        _connected = false;
        _deviceName = null;
        _clearReading();
      });
    }
    try {
      await _bluetooth.disconnect();
    } catch (error) {
      _notice(_errorText(error));
    }
  }

  Future<void> _refreshStatus() async {
    if (!_connected) return;
    try {
      await _writeLine('STATUS?');
    } catch (error) {
      _notice(_errorText(error));
    }
  }

  Future<void> _sendCommand(String key, String value) async {
    if (!_connected || _pending.containsKey(key)) return;
    setState(() => _pending[key] = value);
    _timeouts[key] = Timer(const Duration(seconds: 4), () {
      if (!mounted || _pending[key] != value) return;
      setState(() {
        _finishPending(key);
        if (key == 'LAMP') _lampOn = null;
        if (key == 'PLUG') _plugOn = null;
        if (key == 'LIMIT') _confirmedLimit = null;
      });
      _notice('No confirmation for $key. Requesting status.');
      unawaited(_refreshStatus());
    });
    try {
      await _writeLine('$key:$value');
    } catch (error) {
      if (!mounted) return;
      if (_pending[key] == value) {
        setState(() {
          _finishPending(key);
          if (key == 'LAMP') _lampOn = null;
          if (key == 'PLUG') _plugOn = null;
          if (key == 'LIMIT') _confirmedLimit = null;
        });
        unawaited(_refreshStatus());
      }
      _notice(_errorText(error));
    }
  }

  void _finishPending(String key) {
    _pending.remove(key);
    _timeouts.remove(key)?.cancel();
  }

  void _onEvent(BluetoothEvent event) {
    if (!mounted || _demo) return;
    if (event.type == 'disconnected') {
      final wasConnected = _connected;
      setState(() {
        _connected = false;
        _deviceName = null;
        _clearReading();
      });
      if (wasConnected) {
        _notice('Bluetooth disconnected.');
      } else {
        _log('SYS', 'Bluetooth disconnected.');
      }
    } else if (event.type == 'error') {
      _notice(event.value ?? 'Bluetooth error');
    } else if (event.type == 'line' &&
        (_connected || (_busy && _deviceName != null))) {
      final line = event.value;
      if (line != null) {
        _log('RX', line);
        _handleLine(line);
      }
    }
  }

  void _handleLine(String line) {
    if (line.startsWith('ERR:')) {
      final command = line.substring(4);
      final key = command.split(':').first;
      if (_pending[key] != null && command == '$key:${_pending[key]}') {
        setState(() => _finishPending(key));
      }
      _notice('Board rejected: $command');
      return;
    }
    final match = RegExp(r'^(ACK:)?(LAMP|PLUG|LIMIT|DOOR|TEMP|ALARM):([^:]+)$')
        .firstMatch(line);
    if (match == null) return;
    final ack = match.group(1) != null;
    final key = match.group(2)!;
    final value = match.group(3)!;
    bool historyChanged = false;
    setState(() {
      switch (key) {
        case 'LAMP':
        case 'PLUG':
          if (value != '0' && value != '1') return;
          if (key == 'LAMP') {
            _lampOn = value == '1';
          } else {
            _plugOn = value == '1';
          }
          if (ack && _pending[key] == value) _finishPending(key);
          break;
        case 'LIMIT':
          if (!ack) return;
          final limit = int.tryParse(value);
          if (limit == null || limit < -999 || limit > 999) return;
          _confirmedLimit = limit;
          if (_pending[key] == value) _finishPending(key);
          break;
        case 'TEMP':
          if (ack) return;
          final temperature = double.tryParse(value);
          if (temperature == null || !temperature.isFinite) return;
          _temperature = temperature;
          _updatedAt = DateTime.now();
          break;
        case 'DOOR':
          if (ack || (value != 'OPEN' && value != 'CLOSED')) return;
          final open = value == 'OPEN';
          // First report is a baseline, not evidence of a new door movement.
          if (_doorOpen != null && _doorOpen != open) {
            _doorHistory.insert(0, DoorEvent(open, DateTime.now()));
            historyChanged = true;
          }
          _doorOpen = open;
          break;
        case 'ALARM':
          if (ack || (value != '0' && value != '1')) return;
          _boardAlarm = value == '1';
          _alarmKnown = true;
          break;
      }
    });
    if (historyChanged) _persistHistory();
  }

  void _setRelay(String key, bool value) {
    if (_demo) {
      setState(() {
        if (key == 'LAMP') {
          _lampOn = value;
        } else {
          _plugOn = value;
        }
      });
    } else {
      unawaited(_sendCommand(key, value ? '1' : '0'));
    }
  }

  bool _demo = false;
  bool? _lampOn;
  bool? _plugOn;
  bool? _doorOpen;
  double? _temperature;
  DateTime? _updatedAt;
  int _draftLimit = 30;
  int _appliedLimit = 30;
  final List<DoorEvent> _doorHistory = [];

  bool get _alarm => _demo
      ? _temperature != null && _temperature! > _appliedLimit
      : _connected && _alarmKnown && _boardAlarm;

  void _toggleDemo() {
    if (_connected || _busy) return;
    setState(() {
      _demo = !_demo;
      _lampOn = _demo ? false : null;
      _plugOn = _demo ? false : null;
      _doorOpen = _demo ? false : null;
      _temperature = _demo ? 27.5 : null;
      _updatedAt = _demo ? DateTime.now() : null;
      _draftLimit = 30;
      _appliedLimit = 30;
      _demoHistory.clear();
    });
  }

  void _simulateDoor() {
    if (!_demo) return;
    setState(() {
      final open = !(_doorOpen ?? false);
      _doorOpen = open;
      _demoHistory.insert(0, DoorEvent(open, DateTime.now()));
    });
  }

  void _simulateTemperature(double delta) {
    if (!_demo) return;
    setState(() {
      _temperature = (_temperature ?? 27.5) + delta;
      _updatedAt = DateTime.now();
    });
  }

  void _applyLimit() {
    if (_connected) {
      unawaited(_sendCommand('LIMIT', _draftLimit.toString()));
      return;
    }
    if (!_demo) return;
    setState(() => _appliedLimit = _draftLimit);
    ScaffoldMessenger.of(context).showSnackBar(
      SnackBar(content: Text('Demo limit set to $_appliedLimit°C')),
    );
  }

  String _time(DateTime time) => MaterialLocalizations.of(
    context,
  ).formatTimeOfDay(TimeOfDay.fromDateTime(time), alwaysUse24HourFormat: true);

  Widget _panel(Widget child) => Container(
    width: double.infinity,
    padding: const EdgeInsets.all(16),
    decoration: BoxDecoration(
      color: Colors.white,
      borderRadius: BorderRadius.circular(20),
      border: Border.all(color: const Color(0xFFE2E8F0)),
    ),
    child: child,
  );

  Widget _sectionTitle(String title) => Padding(
    padding: const EdgeInsets.only(bottom: 8),
    child: Text(
      title,
      style: const TextStyle(
        color: ink,
        fontSize: 18,
        fontWeight: FontWeight.w700,
      ),
    ),
  );

  Widget _connectionCard() => _panel(
    Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Row(
          children: [
            const Icon(Icons.bluetooth, color: blue, size: 30),
            const SizedBox(width: 12),
            Expanded(
              child: Column(
                crossAxisAlignment: CrossAxisAlignment.start,
                children: [
                  const Text(
                    'HC-05 Bluetooth',
                    style: TextStyle(fontWeight: FontWeight.bold),
                  ),
                  Text(
                    _demo
                        ? 'Simulation active • No Bluetooth'
                        : _connected
                        ? 'Connected to ${_deviceName ?? 'HC-05'}'
                        : _busy
                        ? 'Selecting / connecting…'
                        : 'Disconnected',
                    style: TextStyle(color: _active ? green : muted),
                  ),
                ],
              ),
            ),
          ],
        ),
        const SizedBox(height: 12),
        SizedBox(
          width: double.infinity,
          child: FilledButton.icon(
            onPressed: _busy || _demo || !_historyReady
                ? null
                : _connected
                ? _disconnect
                : _chooseDevice,
            icon: Icon(_connected ? Icons.bluetooth_disabled : Icons.bluetooth),
            label: Text(_connected ? 'Disconnect' : 'Connect Bluetooth'),
          ),
        ),
        const SizedBox(height: 8),
        SizedBox(
          width: double.infinity,
          child: FilledButton.tonalIcon(
            onPressed: _connected || _busy ? null : _toggleDemo,
            icon: Icon(_demo ? Icons.stop_circle_outlined : Icons.play_arrow),
            label: Text(_demo ? 'Stop demo' : 'Start demo'),
          ),
        ),
      ],
    ),
  );

  Widget _temperatureCard() => _panel(
    Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        const Row(
          children: [
            Icon(Icons.thermostat, color: blue),
            SizedBox(width: 8),
            Text('Room temperature', style: TextStyle(color: muted)),
          ],
        ),
        const SizedBox(height: 10),
        Text(
          '${_temperature?.toStringAsFixed(1) ?? '--.-'}°C',
          style: const TextStyle(
            color: ink,
            fontSize: 46,
            fontWeight: FontWeight.bold,
          ),
        ),
        Text(
          _updatedAt == null
              ? 'Awaiting sensor data'
              : '${_demo ? 'Demo reading' : 'Sensor reading'} • Updated ${_time(_updatedAt!)}:${_updatedAt!.second.toString().padLeft(2, '0')}',
          style: const TextStyle(color: muted),
        ),
        const Divider(height: 28),
        const Text(
          'Temperature limit',
          style: TextStyle(fontWeight: FontWeight.w600),
        ),
        const SizedBox(height: 6),
        Wrap(
          spacing: 6,
          crossAxisAlignment: WrapCrossAlignment.center,
          children: [
            IconButton.outlined(
              tooltip: 'Decrease limit',
              onPressed: _draftLimit > -999
                  ? () => setState(() => _draftLimit--)
                  : null,
              icon: const Icon(Icons.remove),
            ),
            Text(
              '$_draftLimit°C',
              style: const TextStyle(fontSize: 22, fontWeight: FontWeight.bold),
            ),
            IconButton.outlined(
              tooltip: 'Increase limit',
              onPressed: _draftLimit < 999
                  ? () => setState(() => _draftLimit++)
                  : null,
              icon: const Icon(Icons.add),
            ),
            FilledButton(
              onPressed: _active && !_pending.containsKey('LIMIT')
                  ? _applyLimit
                  : null,
              child: Text(_pending.containsKey('LIMIT') ? 'Sending…' : 'Set'),
            ),
          ],
        ),
        Text(
          _demo
              ? 'Applied demo limit: $_appliedLimit°C'
              : _confirmedLimit == null
              ? 'Board limit: not confirmed'
              : 'Board limit: $_confirmedLimit°C',
          style: const TextStyle(color: muted, fontSize: 12),
        ),
      ],
    ),
  );

  Widget _applianceCard(
    String title,
    IconData icon,
    bool? isOn,
    ValueChanged<bool> onChanged,
    String key,
  ) => _panel(
    Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Icon(
          icon,
          size: 32,
          color: isOn == true ? const Color(0xFFD97706) : muted,
        ),
        const SizedBox(height: 12),
        Text(title, style: const TextStyle(fontWeight: FontWeight.bold)),
        const SizedBox(height: 8),
        Wrap(
          spacing: 4,
          crossAxisAlignment: WrapCrossAlignment.center,
          children: [
            Text(
              _pending.containsKey(key)
                  ? 'Pending'
                  : isOn == null
                  ? 'Unknown'
                  : isOn
                  ? 'ON'
                  : 'OFF',
              style: TextStyle(color: isOn == true ? green : muted),
            ),
            Switch(
              value: isOn ?? false,
              onChanged: _active && isOn != null && !_pending.containsKey(key)
                  ? onChanged
                  : null,
            ),
          ],
        ),
      ],
    ),
  );

  Widget _doorCard() {
    final status = _doorOpen == null
        ? 'UNKNOWN'
        : _doorOpen!
        ? 'OPEN'
        : 'CLOSED';
    final color = _doorOpen == null
        ? muted
        : _doorOpen!
        ? red
        : green;
    return _panel(
      Row(
        children: [
          Icon(
            _doorOpen == true ? Icons.meeting_room : Icons.door_front_door,
            color: color,
            size: 32,
          ),
          const SizedBox(width: 12),
          const Expanded(
            child: Text(
              'Door status',
              style: TextStyle(fontWeight: FontWeight.bold),
            ),
          ),
          Text(
            status,
            style: TextStyle(color: color, fontWeight: FontWeight.bold),
          ),
        ],
      ),
    );
  }

  Widget _historyCard() => _panel(
    Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Row(
          children: [
            const Icon(Icons.history, color: blue),
            const SizedBox(width: 8),
            const Expanded(
              child: Text(
                'Door history',
                style: TextStyle(fontWeight: FontWeight.bold),
              ),
            ),
            TextButton(
              onPressed: _demo
                  ? () => _simulateTemperature(0)
                  : _connected
                  ? _refreshStatus
                  : null,
              child: const Text('Refresh status'),
            ),
          ],
        ),
        const Divider(),
        if (_demo)
          const Text(
            'Demo history is temporary and is not saved.',
            style: TextStyle(color: muted, fontSize: 12),
          )
        else if (_historyLoading)
          const Text('Loading saved history…', style: TextStyle(color: muted))
        else if (_historyError != null) ...[
          Text(_historyError!, style: const TextStyle(color: red)),
          TextButton(
            onPressed: _historyReady ? _persistHistory : _retryLoadHistory,
            child: const Text('Retry'),
          ),
        ] else
          Text(
            _historySaving
                ? 'Saving history…'
                : '${_doorHistory.length} saved events',
            style: const TextStyle(color: muted, fontSize: 12),
          ),
        if (_visibleHistory.isEmpty && (_demo || _historyReady))
          const Text('No events yet', style: TextStyle(color: muted))
        else
          for (final event in _visibleHistory)
            ListTile(
              contentPadding: EdgeInsets.zero,
              dense: true,
              leading: Icon(
                event.isOpen ? Icons.meeting_room : Icons.door_front_door,
                color: event.isOpen ? red : green,
              ),
              title: Text(event.isOpen ? 'Door opened' : 'Door closed'),
              subtitle: Text(
                MaterialLocalizations.of(context).formatMediumDate(event.time),
              ),
              trailing: Text(
                '${_time(event.time)}:${event.time.second.toString().padLeft(2, '0')}',
              ),
            ),
      ],
    ),
  );

  Widget _demoControls() => _panel(
    Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        const Text(
          'Simulated hardware controls',
          style: TextStyle(fontWeight: FontWeight.bold),
        ),
        const SizedBox(height: 6),
        const Text(
          'For development only. No commands are sent to hardware.',
          style: TextStyle(color: muted),
        ),
        const SizedBox(height: 10),
        Wrap(
          spacing: 8,
          runSpacing: 8,
          children: [
            OutlinedButton(
              onPressed: _simulateDoor,
              child: Text(_doorOpen == true ? 'Close door' : 'Open door'),
            ),
            OutlinedButton(
              onPressed: () => _simulateTemperature(1),
              child: const Text('Temp +1°'),
            ),
            OutlinedButton(
              onPressed: () => _simulateTemperature(-1),
              child: const Text('Temp −1°'),
            ),
          ],
        ),
      ],
    ),
  );

  String _terminalTime(DateTime time) =>
      '${time.hour.toString().padLeft(2, '0')}:'
      '${time.minute.toString().padLeft(2, '0')}:'
      '${time.second.toString().padLeft(2, '0')}';

  Future<void> _sendTerminalCommand(String text) async {
    if (!_connected || _demo || _sendingRawCommand) return;
    final line = text.trim();
    if (line.isEmpty ||
        line.length > 512 ||
        line.codeUnits.any((c) => c < 32 || c > 126)) {
      _notice('Enter one printable ASCII command (1–512 characters).');
      return;
    }
    final key = line.split(':').first;
    if (_pending.containsKey(key)) {
      _notice('Wait for the pending $key confirmation.');
      return;
    }
    if (line == 'STATUS?') {
      await _refreshStatus();
      return;
    }
    final relay = RegExp(r'^(LAMP|PLUG):([01])$').firstMatch(line);
    if (relay != null) {
      await _sendCommand(relay.group(1)!, relay.group(2)!);
      return;
    }
    final limit = RegExp(r'^LIMIT:(-?[0-9]{1,3})$').firstMatch(line);
    if (limit != null) {
      await _sendCommand('LIMIT', limit.group(1)!);
      return;
    }
    // Other printable commands are useful for testing firmware error handling.
    setState(() => _sendingRawCommand = true);
    try {
      await _writeLine(line);
    } catch (error) {
      _notice('Send failed: ${_errorText(error)}');
    } finally {
      if (mounted) setState(() => _sendingRawCommand = false);
    }
  }

  void _submitTerminalInput() {
    final line = _terminalInput.text;
    if (line.trim().isEmpty) return;
    _terminalInput.clear();
    unawaited(_sendTerminalCommand(line));
  }

  Future<void> _copyTerminalLog() async {
    final text = _terminalLog.reversed
        .map(
          (entry) =>
              '${entry.time.toIso8601String()} ${entry.direction} ${entry.message}',
        )
        .join('\n');
    try {
      await Clipboard.setData(ClipboardData(text: text));
      if (!mounted) return;
      ScaffoldMessenger.of(context).showSnackBar(
        const SnackBar(content: Text('Communication log copied.')),
      );
    } catch (error) {
      _notice('Copy failed: ${_errorText(error)}');
    }
  }

  Widget _terminalPage() {
    final entries = _terminalLog
        .where(
          (entry) =>
              _showTemperatureMessages ||
              entry.direction != 'RX' ||
              !entry.message.startsWith('TEMP:'),
        )
        .toList();
    final canSend = _connected && !_demo && !_sendingRawCommand;
    const commands = [
      'LAMP:1',
      'LAMP:0',
      'PLUG:1',
      'PLUG:0',
      'LIMIT:25',
      'STATUS?',
    ];
    return Padding(
      padding: const EdgeInsets.all(16),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.stretch,
        children: [
          Row(
            children: [
              const Icon(Icons.terminal, color: blue),
              const SizedBox(width: 8),
              const Expanded(
                child: Text(
                  'Bluetooth terminal',
                  style: TextStyle(fontWeight: FontWeight.bold, fontSize: 18),
                ),
              ),
              Text(
                _connected ? 'Connected' : 'Offline',
                style: TextStyle(color: _connected ? green : muted),
              ),
            ],
          ),
          Text(
            _connected
                ? 'TX = write attempt; RX = board response.'
                : 'Connect to the HC-05 on the Dashboard to send commands.',
            style: const TextStyle(color: muted, fontSize: 12),
          ),
          SwitchListTile(
            contentPadding: EdgeInsets.zero,
            dense: true,
            title: const Text('Show temperature messages'),
            value: _showTemperatureMessages,
            onChanged: (value) =>
                setState(() => _showTemperatureMessages = value),
          ),
          Expanded(
            child: Container(
              decoration: BoxDecoration(
                color: const Color(0xFF111827),
                borderRadius: BorderRadius.circular(16),
              ),
              padding: const EdgeInsets.all(12),
              child: Column(
                children: [
                  Row(
                    children: [
                      const Expanded(
                        child: Text(
                          'LOG · newest first',
                          style: TextStyle(color: Colors.white70, fontSize: 12),
                        ),
                      ),
                      IconButton(
                        tooltip: 'Copy all log entries',
                        color: Colors.white70,
                        onPressed: _terminalLog.isEmpty
                            ? null
                            : _copyTerminalLog,
                        icon: const Icon(Icons.copy),
                      ),
                      IconButton(
                        tooltip: 'Clear terminal log',
                        color: Colors.white70,
                        onPressed: _terminalLog.isEmpty
                            ? null
                            : () => setState(() => _terminalLog.clear()),
                        icon: const Icon(Icons.delete_outline),
                      ),
                    ],
                  ),
                  const Divider(color: Colors.white24),
                  Expanded(
                    child: entries.isEmpty
                        ? const Center(
                            child: Text(
                              'No messages to display',
                              style: TextStyle(color: Colors.white60),
                            ),
                          )
                        : ListView.builder(
                            itemCount: entries.length,
                            itemBuilder: (context, index) {
                              final entry = entries[index];
                              final color = entry.direction == 'TX'
                                  ? const Color(0xFF86EFAC)
                                  : entry.direction == 'RX'
                                  ? const Color(0xFF93C5FD)
                                  : const Color(0xFFFCD34D);
                              return Padding(
                                padding: const EdgeInsets.symmetric(
                                  vertical: 3,
                                ),
                                child: SelectableText(
                                  '${_terminalTime(entry.time)}  ${entry.direction}  ${entry.message}',
                                  style: TextStyle(
                                    color: color,
                                    fontFamily: 'monospace',
                                    fontSize: 12,
                                  ),
                                ),
                              );
                            },
                          ),
                  ),
                ],
              ),
            ),
          ),
          const SizedBox(height: 8),
          const Text(
            'Quick commands',
            style: TextStyle(color: muted, fontSize: 12),
          ),
          Wrap(
            spacing: 6,
            runSpacing: 2,
            children: [
              for (final command in commands)
                OutlinedButton(
                  style: OutlinedButton.styleFrom(
                    visualDensity: VisualDensity.compact,
                    padding: const EdgeInsets.symmetric(horizontal: 10),
                  ),
                  onPressed:
                      canSend && !_pending.containsKey(command.split(':').first)
                      ? () => unawaited(_sendTerminalCommand(command))
                      : null,
                  child: Text(command, style: const TextStyle(fontSize: 11)),
                ),
            ],
          ),
          const SizedBox(height: 8),
          Row(
            children: [
              Expanded(
                child: TextField(
                  controller: _terminalInput,
                  enabled: canSend,
                  autocorrect: false,
                  enableSuggestions: false,
                  textInputAction: TextInputAction.send,
                  onSubmitted: (_) => _submitTerminalInput(),
                  decoration: const InputDecoration(
                    hintText: 'Enter command…',
                    border: OutlineInputBorder(),
                    isDense: true,
                  ),
                ),
              ),
              const SizedBox(width: 8),
              IconButton.filled(
                tooltip: 'Send command',
                onPressed: canSend ? _submitTerminalInput : null,
                icon: const Icon(Icons.send),
              ),
            ],
          ),
        ],
      ),
    );
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        backgroundColor: const Color(0xFFF1F5F9),
        title: const Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Text(
              'Smart Home',
              style: TextStyle(color: ink, fontWeight: FontWeight.bold),
            ),
            Text(
              'Home Appliances Control',
              style: TextStyle(color: muted, fontSize: 12),
            ),
          ],
        ),
        actions: const [
          Padding(
            padding: EdgeInsets.only(right: 18),
            child: Icon(Icons.home_rounded, color: blue, size: 30),
          ),
        ],
      ),
      body: SafeArea(
        child: Center(
          child: ConstrainedBox(
            constraints: const BoxConstraints(maxWidth: 600),
            child: _selectedTab == 1
                ? LayoutBuilder(
                    builder: (context, constraints) {
                      final height = constraints.maxHeight < 580
                          ? 580.0
                          : constraints.maxHeight;
                      return SingleChildScrollView(
                        child: SizedBox(height: height, child: _terminalPage()),
                      );
                    },
                  )
                : ListView(
                    padding: const EdgeInsets.all(16),
                    children: [
                      _connectionCard(),
                      const SizedBox(height: 12),
                      if (_alarm) ...[
                        Container(
                          padding: const EdgeInsets.all(14),
                          decoration: BoxDecoration(
                            color: const Color(0xFFFEE2E2),
                            borderRadius: BorderRadius.circular(16),
                          ),
                          child: const Row(
                            children: [
                              Icon(Icons.warning_amber_rounded, color: red),
                              SizedBox(width: 8),
                              Expanded(
                                child: Text(
                                  'Temperature above limit!',
                                  style: TextStyle(
                                    color: red,
                                    fontWeight: FontWeight.bold,
                                  ),
                                ),
                              ),
                            ],
                          ),
                        ),
                        const SizedBox(height: 12),
                      ],
                      _temperatureCard(),
                      const SizedBox(height: 18),
                      _sectionTitle('Appliances'),
                      Row(
                        crossAxisAlignment: CrossAxisAlignment.start,
                        children: [
                          Expanded(
                            child: _applianceCard(
                              'Lamp',
                              Icons.lightbulb_outline,
                              _lampOn,
                              (value) => _setRelay('LAMP', value),
                              'LAMP',
                            ),
                          ),
                          const SizedBox(width: 12),
                          Expanded(
                            child: _applianceCard(
                              'Power plug',
                              Icons.power,
                              _plugOn,
                              (value) => _setRelay('PLUG', value),
                              'PLUG',
                            ),
                          ),
                        ],
                      ),
                      const SizedBox(height: 12),
                      _doorCard(),
                      const SizedBox(height: 12),
                      _historyCard(),
                      if (_demo) ...[
                        const SizedBox(height: 12),
                        _demoControls(),
                      ],
                    ],
                  ),
          ),
        ),
      ),
      bottomNavigationBar: NavigationBar(
        selectedIndex: _selectedTab,
        onDestinationSelected: (index) {
          FocusScope.of(context).unfocus();
          setState(() => _selectedTab = index);
        },
        destinations: const [
          NavigationDestination(
            icon: Icon(Icons.home_outlined),
            selectedIcon: Icon(Icons.home),
            label: 'Dashboard',
          ),
          NavigationDestination(icon: Icon(Icons.terminal), label: 'Terminal'),
        ],
      ),
    );
  }
}
