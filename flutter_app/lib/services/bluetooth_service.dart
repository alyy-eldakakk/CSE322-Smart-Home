import 'package:flutter/services.dart';

class PairedBluetoothDevice {
  const PairedBluetoothDevice({required this.name, required this.address});

  final String name;
  final String address;

  factory PairedBluetoothDevice.fromMap(Map<dynamic, dynamic> map) {
    return PairedBluetoothDevice(
      name: map['name'] as String,
      address: map['address'] as String,
    );
  }
}

class BluetoothEvent {
  const BluetoothEvent(this.type, this.value);

  final String type;
  final String? value;
}

class BluetoothService {
  static const _methods = MethodChannel('smart_home/bluetooth');

  static const _eventChannel = EventChannel('smart_home/bluetooth_events');

  late final Stream<BluetoothEvent> events = _eventChannel
      .receiveBroadcastStream()
      .map((dynamic event) {
        final map = event as Map<dynamic, dynamic>;

        return BluetoothEvent(map['type'] as String, map['value'] as String?);
      });

  Future<bool> requestPermission() async =>
      await _methods.invokeMethod<bool>('requestPermission') ?? false;

  Future<List<PairedBluetoothDevice>> getPairedDevices() async {
    final devices = await _methods.invokeListMethod<dynamic>(
      'getPairedDevices',
    );

    return (devices ?? [])
        .map((item) => PairedBluetoothDevice.fromMap(item as Map))
        .toList();
  }

  Future<void> connect(String address) =>
      _methods.invokeMethod<void>('connect', {'address': address});

  Future<void> disconnect() => _methods.invokeMethod<void>('disconnect');

  Future<void> sendLine(String line) {
    if (line.isEmpty ||
        line.length > 512 ||
        line.codeUnits.any((c) => c < 32 || c > 126)) {
      throw ArgumentError('Send one printable ASCII line without a newline.');
    }

    return _methods.invokeMethod<void>('sendLine', {'line': line});
  }
}
