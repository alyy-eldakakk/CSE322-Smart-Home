import 'dart:convert';

import 'package:shared_preferences/shared_preferences.dart';

class DoorEvent {
  const DoorEvent(this.isOpen, this.time);

  final bool isOpen;
  final DateTime time;

  Map<String, Object> toJson() => {
    'isOpen': isOpen,
    'time': time.toUtc().toIso8601String(),
  };

  factory DoorEvent.fromJson(Map<String, dynamic> json) {
    return DoorEvent(
      json['isOpen'] as bool,
      DateTime.parse(json['time'] as String).toLocal(),
    );
  }
}

class DoorHistoryService {
  static const _key = 'smart_home.door_history.v1';
  final SharedPreferencesAsync _preferences = SharedPreferencesAsync();

  Future<List<DoorEvent>> load() async {
    final raw = await _preferences.getString(_key);
    if (raw == null) return [];
    final records = jsonDecode(raw) as List<dynamic>;
    return records.map((record) {
      return DoorEvent.fromJson(Map<String, dynamic>.from(record as Map));
    }).toList();
  }

  Future<void> save(List<DoorEvent> events) async {
    final raw = jsonEncode(events.map((event) => event.toJson()).toList());
    await _preferences.setString(_key, raw);
  }
}
