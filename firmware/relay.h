/******************************************************************************
 * File: relay.h
 * Module: Relay HAL (Hardware Abstraction Layer)
 * Description: Controls 2-channel 5 V relay module:
 *              - Channel 1 (Lamp): PA2
 *              - Channel 2 (Plug): PA3
 ******************************************************************************/

#ifndef RELAY_H_
#define RELAY_H_

#include <stdint.h>
#include "dio.h"

/* Logical Relay Channels */
#define RELAY_LAMP          0U
#define RELAY_PLUG          1U

/* Fixed Project Pin Map */
#define RELAY_PORT          PORTA
#define RELAY_LAMP_PIN      PIN2
#define RELAY_PLUG_PIN      PIN3

/*
 * Standard 2-channel optocoupler 5 V relay modules (Songle SRD-05VDC-SL-C)
 * are ACTIVE-LOW:
 *   IN = LOW  (0 V)   -> Relay ON  (COM connected to NO)
 *   IN = HIGH (3.3 V) -> Relay OFF (COM disconnected from NO)
 * If your module has an H/L trigger jumper set to HIGH, change LOW to HIGH.
 */
#define RELAY_ACTIVE_LEVEL  LOW

#define RELAY_OFF           0U
#define RELAY_ON            1U

void Relay_Init(void);
void Relay_Set(uint8_t relay, uint8_t state);
uint8_t Relay_Get(uint8_t relay);
void Relay_Refresh(void);

#endif /* RELAY_H_ */
