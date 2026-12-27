# CSE322 | Smart Home

An Android app communicates with a Tiva C microcontroller over Bluetooth to control a lamp and power outlet, monitor temperature and track door activity.

| Submission | Contents |
| --- | --- |
| [Demo video](demo/Embedded_video.mp4) | Download the MP4 using **View raw** if GitHub does not show a player. |
| [Download SmartHome.apk](https://github.com/alyy-eldakakk/CSE322-Smart-Home/raw/refs/heads/main/apk/SmartHome.apk) | Android app for ARM64 devices (94.1 MiB) |
| [Flutter app](flutter_app/) | Dart source, Android project and Bluetooth service |
| [Tiva C firmware](firmware/) | Embedded C and IAR workspace for the TM4C123GH6PM |
| [Project report](report/Home_Appliances_Control.pdf) | Home Appliances Control (PDF) |

## Build the Android app

Use Flutter with Dart 3.15.0-235.1.beta or a compatible newer 3.x SDK and the Android SDK.

~~~sh
cd flutter_app
flutter pub get
flutter build apk --debug
~~~

The APK is written to `build/app/outputs/flutter-apk/app-debug.apk`.

## Build the firmware

Open [Done.eww](firmware/Done.eww) in IAR Embedded Workbench for Arm. Select HomeAppliances and choose **Project > Make**. Connect the Tiva C board through its debug USB port before downloading the firmware.
