# Flashing the TM4C123GH6PM Firmware (IAR Embedded Workbench)

All firmware files in this folder are **100% self-contained** — `tm4c123gh6pm.h`, `inc/hw_nvic.h`, `inc/hw_types.h`, and `startup_ewarm.c` are already included so you do not need any external TivaWare path dependencies.

---

## Step-by-Step IAR Project Setup & Flashing

1. **Create Project in IAR Embedded Workbench for ARM**
   - Open **IAR Embedded Workbench**.
   - Click **Project → Create New Project...**
   - Select **Empty project** (under *Toolchain: ARM*), click **OK**, and save the `.ewp` project file right inside this `firmware/` folder (e.g., `HomeAppliances.ewp`).

2. **Add All Firmware Source Files**
   - Right-click your project in the Workspace pane → **Add → Add Files...**
   - Select all **12 `.c` files** in `firmware/`:
     - `main.c`
     - `app.c`
     - `protocol.c`
     - `bluetooth.c`
     - `relay.c`
     - `door.c`
     - `lm35.c`
     - `uart1.c`
     - `systick.c`
     - `dio.c`
     - `adc.c`
     - `startup_ewarm.c`

3. **Configure Target Device (`TM4C123GH6PM`)**
   - Right-click the project → **Options...** (or press **Alt+F7**).
   - Under **General Options → Target**:
     - Select **Device** → `Texas Instruments` → `TM4C123x` → **`Texas Instruments TM4C123GH6PM`**.
   - Under **C/C++ Compiler → Preprocessor**:
     - In *Additional include directories (one per line)*, add:
       ```text
       $PROJ_DIR$
       ```

4. **Configure Hardware Debugger (`TI Stellaris ICDI`)**
   - Still in **Options...**, select **Debugger → Setup**:
     - Set **Driver** to **`TI Stellaris`** (or *TI XDS / Stellaris ICDI* in newer IAR 9.x).
   - Under **Debugger → Download**:
     - Check **Use flash loader(s)** (and **Verify download**).
   - Click **OK**.

5. **Compile and Flash to Tiva C LaunchPad**
   - Ensure the slide switch on the top-left of your **TM4C123G LaunchPad** is switched to **DEBUG** (right position) and your micro-USB cable is plugged into the **top DEBUG USB port**.
   - Press **F7** (*Project → Make*) — the firmware will compile cleanly with **0 errors, 0 warnings**.
   - Press **Ctrl+D** (*Project → Download and Debug*) to flash the TM4C123GH6PM internal Flash memory.
   - Press **F5** (*Debug → Go*) to start running, or click **Stop Debugging** (`Ctrl+Shift+D`) and press the LaunchPad **RESET** button to run standalone!

---

## Hardware Pre-Power Checklist

1. **Common Ground:** Verify `GND` of your external 5 V (≥ 1 A) supply is connected to a `GND` pin on the TM4C123G LaunchPad (`J3.2` or `J2.1`).
2. **HC-05 Crossover:**
   - HC-05 `TXD` → LaunchPad **`PB0`** (`U1Rx`)
   - HC-05 `RXD` → LaunchPad **`PB1`** (`U1Tx`)
   - HC-05 `VCC` → External `+5 V`, `GND` → Common `GND`
3. **LM35 Orientation (Flat face toward you, legs down):**
   - Left leg (`+Vs`) → External `+5 V`
   - Middle leg (`OUT`) → LaunchPad **`PE3`** (`AIN0`)
   - Right leg (`GND`) → Common `GND`
4. **Relays (`PA2` & `PA3`):**
   - `IN1` (Lamp) → **`PA2`**, `IN2` (Plug) → **`PA3`**, `VCC` → `+5 V`, `GND` → Common `GND`.
   - If your relay operates backwards (turns ON when app says OFF), open `relay.h` and change `#define RELAY_ACTIVE_LEVEL LOW` to `HIGH`.
5. **Magnetic Door Switch (`PA4`):**
   - One wire → **`PA4`**, other wire → Common `GND` (no external resistor needed; firmware enables internal pull-up on `PA4`).
