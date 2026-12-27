/******************************************************************************
 * File: relay.c
 * Module: Relay HAL (Hardware Abstraction Layer)
 * Description: Lamp relay (PA2) and Plug relay (PA3) control
 ******************************************************************************/

#include "relay.h"
#include "dio.h"

static uint8_t relayState[2] = {RELAY_OFF, RELAY_OFF};

static uint8_t GetPin(uint8_t relay)
{
    return (relay == RELAY_LAMP) ? RELAY_LAMP_PIN : RELAY_PLUG_PIN;
}

void Relay_Init(void)
{
    DIO_Init(RELAY_PORT, RELAY_LAMP_PIN, OUTPUT);
    DIO_Init(RELAY_PORT, RELAY_PLUG_PIN, OUTPUT);

#if (RELAY_ACTIVE_LEVEL == LOW)
    /* 5-V tolerant Open-Drain eliminates 5V -> 3.3V push-pull sneak current
     * and maximizes noise margin against 220V switching-arc EMI. */
    DIO_SetODR(RELAY_PORT, RELAY_LAMP_PIN, ENABLE);
    DIO_SetODR(RELAY_PORT, RELAY_PLUG_PIN, ENABLE);
#endif

    Relay_Set(RELAY_LAMP, RELAY_OFF);
    Relay_Set(RELAY_PLUG, RELAY_OFF);
}

void Relay_Set(uint8_t relay, uint8_t state)
{
    uint8_t cleanState = (state != RELAY_OFF) ? RELAY_ON : RELAY_OFF;
    uint8_t idx = (relay == RELAY_LAMP) ? 0U : 1U;
    uint8_t level;

    if (cleanState == RELAY_ON)
    {
        level = RELAY_ACTIVE_LEVEL;
    }
    else
    {
        level = (RELAY_ACTIVE_LEVEL == LOW) ? HIGH : LOW;
    }

    DIO_WritePin(RELAY_PORT, GetPin(relay), level);
    relayState[idx] = cleanState;
}

uint8_t Relay_Get(uint8_t relay)
{
    uint8_t idx = (relay == RELAY_LAMP) ? 0U : 1U;
    return relayState[idx];
}

void Relay_Refresh(void)
{
    Relay_Set(RELAY_LAMP, relayState[0]);
    Relay_Set(RELAY_PLUG, relayState[1]);
}
