package com.smarthome.smarthome

import android.Manifest
import android.annotation.SuppressLint
import android.bluetooth.BluetoothAdapter
import android.bluetooth.BluetoothManager
import android.bluetooth.BluetoothSocket
import android.content.pm.PackageManager
import android.os.Build
import android.os.Handler
import android.os.Looper
import io.flutter.embedding.android.FlutterActivity
import io.flutter.embedding.engine.FlutterEngine
import io.flutter.plugin.common.EventChannel
import io.flutter.plugin.common.MethodChannel
import java.io.IOException
import java.util.UUID
import java.util.concurrent.Executors

class MainActivity : FlutterActivity() {
    private val main = Handler(Looper.getMainLooper())
    private val writer = Executors.newSingleThreadExecutor()
    private val sppUuid = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB")
    private val permissionCode = 701
    // Connection state is accessed only on the Android main thread.
    private var socket: BluetoothSocket? = null
    private var generation = 0L
    private var connected = false
    private var pendingConnect: MethodChannel.Result? = null
    private var pendingPermission: MethodChannel.Result? = null
    private var sink: EventChannel.EventSink? = null

    override fun configureFlutterEngine(flutterEngine: FlutterEngine) {
        super.configureFlutterEngine(flutterEngine)
        val messenger = flutterEngine.dartExecutor.binaryMessenger
        EventChannel(messenger, "smart_home/bluetooth_events")
            .setStreamHandler(object : EventChannel.StreamHandler {
                override fun onListen(arguments: Any?, events: EventChannel.EventSink?) {
                    sink = events
                }
                override fun onCancel(arguments: Any?) {
                    sink = null
                }
            })
        MethodChannel(messenger, "smart_home/bluetooth")
            .setMethodCallHandler { call, result ->
                when (call.method) {
                    "requestPermission" -> requestBluetoothPermission(result)
                    "getPairedDevices" -> pairedDevices(result)
                    "connect" -> connect(call.argument<String>("address"), result)
                    "disconnect" -> {
                        closeConnection(true)
                        result.success(null)
                    }
                    "sendLine" -> sendLine(call.argument<String>("line"), result)
                    else -> result.notImplemented()
                }
            }
    }

    private fun hasPermission(): Boolean =
        Build.VERSION.SDK_INT < Build.VERSION_CODES.S ||
                checkSelfPermission(Manifest.permission.BLUETOOTH_CONNECT) ==
                PackageManager.PERMISSION_GRANTED

    private fun requestBluetoothPermission(result: MethodChannel.Result) {
        if (hasPermission()) {
            result.success(true)
            return
        }
        if (pendingPermission != null) {
            result.error("BUSY", "Permission request already in progress", null)
            return
        }
        pendingPermission = result
        requestPermissions(arrayOf(Manifest.permission.BLUETOOTH_CONNECT), permissionCode)
    }

    override fun onRequestPermissionsResult(
        requestCode: Int, permissions: Array<out String>, grantResults: IntArray
    ) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults)
        if (requestCode == permissionCode) {
            pendingPermission?.success(hasPermission())
            pendingPermission = null
        }
    }

    @SuppressLint("MissingPermission")
    private fun readyAdapter(result: MethodChannel.Result): BluetoothAdapter? {
        if (!hasPermission()) {
            result.error("PERMISSION", "Allow Nearby devices permission first", null)
            return null
        }
        val adapter = getSystemService(BluetoothManager::class.java)?.adapter
        if (adapter == null) {
            result.error("UNSUPPORTED", "Bluetooth is unavailable", null)
            return null
        }
        if (!adapter.isEnabled) {
            result.error("DISABLED", "Turn on Bluetooth in Android Settings", null)
            return null
        }
        return adapter
    }

    @SuppressLint("MissingPermission")
    private fun pairedDevices(result: MethodChannel.Result) {
        try {
            val adapter = readyAdapter(result) ?: return
            val devices = adapter.bondedDevices.map {
                mapOf("name" to (it.name ?: "Unknown device"), "address" to it.address)
            }.sortedBy { it["name"] ?: "" }
            result.success(devices)
        } catch (e: Exception) {
            result.error("BLUETOOTH", e.message ?: "Could not list paired devices", null)
        }
    }

    @SuppressLint("MissingPermission")
    private fun connect(address: String?, result: MethodChannel.Result) {
        try {
            val adapter = readyAdapter(result) ?: return
            val device = adapter.bondedDevices.firstOrNull { it.address == address }
            if (device == null) {
                result.error("NOT_PAIRED", "Pair with the device in Android Settings first", null)
                return
            }
            closeConnection(true)
            val candidate = device.createRfcommSocketToServiceRecord(sppUuid)
            socket = candidate
            val id = generation
            pendingConnect = result
            Thread {
                try {
                    candidate.connect()
                    main.post {
                        if (id == generation && socket === candidate) {
                            connected = true
                            pendingConnect = null
                            result.success(null)
                            startReader(candidate, id)
                        } else {
                            try { candidate.close() } catch (_: IOException) {}
                        }
                    }
                } catch (e: Exception) {
                    main.post {
                        if (id == generation) {
                            pendingConnect = null
                            closeConnection(false)
                            result.error("CONNECT_FAILED", e.message ?: "Connection failed", null)
                        }
                    }
                }
            }.start()
            // Close a stuck connection attempt; closing a BluetoothSocket aborts connect().
            main.postDelayed({
                if (id == generation && !connected && pendingConnect != null) {
                    pendingConnect = null
                    closeConnection(false)
                    result.error("TIMEOUT", "Bluetooth connection timed out", null)
                }
            }, 15000L)
        } catch (e: Exception) {
            result.error("CONNECT_FAILED", e.message ?: "Connection failed", null)
        }
    }

    private fun startReader(active: BluetoothSocket, id: Long) {
        Thread {
            try {
                val input = active.inputStream
                val buffer = ByteArray(1024)
                val line = StringBuilder()
                var invalid = false
                while (true) {
                    val count = input.read(buffer)
                    if (count < 0) break
                    for (i in 0 until count) {
                        val b = buffer[i].toInt() and 0xFF
                        when {
                            b == 10 -> {
                                if (!invalid && line.isNotEmpty()) {
                                    val message = line.toString()
                                    main.post {
                                        if (id == generation) emit("line", message)
                                    }
                                } else if (invalid) {
                                    main.post {
                                        if (id == generation) emit("error", "Invalid or oversized ASCII line")
                                    }
                                }
                                line.setLength(0)
                                invalid = false
                            }
                            b == 13 -> Unit // accept CRLF as well as LF
                            invalid -> Unit
                            b in 32..126 && line.length < 512 -> line.append(b.toChar())
                            else -> invalid = true
                        }
                    }
                }
                main.post { if (id == generation) closeConnection(true) }
            } catch (e: Exception) {
                main.post {
                    if (id == generation) {
                        emit("error", e.message ?: "Bluetooth read failed")
                        closeConnection(true)
                    }
                }
            }
        }.start()
    }

    private fun sendLine(line: String?, result: MethodChannel.Result) {
        val active = socket
        if (!connected || active == null) {
            result.error("DISCONNECTED", "Connect to Bluetooth first", null)
            return
        }
        if (line.isNullOrEmpty() || line.length > 512 || line.any { it.code !in 32..126 }) {
            result.error("INVALID_LINE", "Send one printable ASCII line without a newline", null)
            return
        }
        val id = generation
        writer.execute {
            try {
                active.outputStream.write((line + "\n").toByteArray(Charsets.US_ASCII))
                active.outputStream.flush()
                main.post {
                    if (id == generation) result.success(null)
                    else result.error("DISCONNECTED", "Connection closed", null)
                }
            } catch (e: Exception) {
                main.post {
                    result.error("WRITE_FAILED", e.message ?: "Could not send line", null)
                    if (id == generation) closeConnection(true)
                }
            }
        }
    }

    private fun emit(type: String, value: String? = null) {
        sink?.success(mapOf("type" to type, "value" to value))
    }

    private fun closeConnection(notify: Boolean) {
        val wasActive = connected || pendingConnect != null
        generation++
        connected = false
        val old = socket
        socket = null
        try { old?.close() } catch (_: Exception) {}
        pendingConnect?.error("CANCELLED", "Connection cancelled", null)
        pendingConnect = null
        if (notify && wasActive) emit("disconnected")
    }

    override fun onDestroy() {
        closeConnection(false)
        pendingPermission?.error("CANCELLED", "Activity closed", null)
        pendingPermission = null
        sink = null
        writer.shutdown()
        super.onDestroy()
    }
}
