/******************************************************************************
 * File: main.c
 * Project: Home Appliances Control (CSE322 Fall 2026)
 * Target: TI Tiva C Series TM4C123GH6PM LaunchPad (EK-TM4C123GXL)
 *
 * Architecture:
 *   Interrupts collect asynchronous events with minimal latency:
 *     - UART1_Handler     : Buffers incoming HC-05 bytes into a 64B ring buffer
 *     - GPIOPortA_Handler : Timestamps magnetic door switch edges on PA4
 *     - SystickHandler    : Maintains 1 ms clock & raises 1-second timer flag
 *   Main loop processes collected events and sleeps via WFI between interrupts.
 *
 * Fixed Hardware Pin Map:
 *   - PA2 -> Lamp relay IN1       (220 V contacts in parallel with wall switch)
 *   - PA3 -> Plug relay IN2       (220 V contacts in series with socket live)
 *   - PA4 <- Magnetic door switch (other wire to GND; internal pull-up enabled)
 *   - PE3 <- LM35 OUT (AIN0)      (10 mV / °C analog output)
 *   - PB0 <- HC-05 TXD (U1Rx)     (9600 baud, 8N1)
 *   - PB1 -> HC-05 RXD (U1Tx)     (9600 baud, 8N1)
 ******************************************************************************/

#include <stdint.h>
#include "systick.h"
#include "relay.h"
#include "door.h"
#include "lm35.h"
#include "bluetooth.h"
#include "app.h"

#ifdef HOST_TEST
#define ENABLE_GLOBAL_IRQ()     do { } while (0)
#define WAIT_FOR_INTERRUPT()    do { } while (0)
#else
#define ENABLE_GLOBAL_IRQ()     __asm("  CPSIE I")
#define WAIT_FOR_INTERRUPT()    __asm("  WFI")
#endif

void Firmware_Init(void)
{
    uint8_t initialDoor;

    /* 1. Initialize MCAL and HAL drivers */
    SysTick_Init();
    Relay_Init();
    Door_Init();
    LM35_Init();
    BT_Init();
    ENABLE_GLOBAL_IRQ();

    /* 2. Seed initial application state & send initial door and temp readings */
    initialDoor = Door_GetState();
    App_Init(initialDoor);
    App_OnDoorChange(initialDoor);
    App_OnTemperature(LM35_ReadTenths());
}

void Firmware_Step(void)
{
    char line[BT_LINE_MAX];

    /* 0. Re-assert relay output pins against transient 220V switching EMI */
    Relay_Refresh();

    /* 1. Complete command line received from mobile app? */
    if (BT_ReadLine(line))
    {
        App_HandleLine(line);
    }

    /* 2. Door switch changed and remained stable for 50 ms? */
    if (Door_Update(Millis()))
    {
        App_OnDoorChange(Door_GetState());
    }

    /* 3. One second elapsed? Sample LM35 and transmit TEMP (+ ALARM on change) */
    if (SysTick_SecondElapsed())
    {
        App_OnTemperature(LM35_ReadTenths());
    }
}

#ifndef HOST_TEST
int main(void)
{
    Firmware_Init();

    while (1)
    {
        Firmware_Step();
        WAIT_FOR_INTERRUPT();
    }
}
#endif
