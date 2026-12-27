/******************************************************************************
 * File: door.h
 * Module: Door HAL (Magnetic Reed Switch)
 * Description: Door status monitoring on PA4 (other switch wire to GND)
 *              Uses GPIO Port A both-edges interrupt + 50 ms main-loop debounce
 ******************************************************************************/

#ifndef DOOR_H_
#define DOOR_H_

#include <stdint.h>
#include "dio.h"

#define DOOR_PORT           PORTA
#define DOOR_PIN            PIN4

/*
 * PA4 has internal pull-up enabled, other reed wire goes to GND:
 *   Door CLOSED (magnet near) -> switch closed -> PA4 = 0
 *   Door OPEN   (magnet away) -> switch open   -> PA4 = 1
 */
#define DOOR_CLOSED         0U
#define DOOR_OPEN           1U

#define DOOR_DEBOUNCE_MS    50UL

/* Configures PA4 input + pull-up + both-edge GPIO interrupt (NVIC IRQ 0) */
void Door_Init(void);

/* Call in main loop with Millis(); returns 1 when debounced state changes */
uint8_t Door_Update(uint32_t nowMs);

/* Returns current confirmed state: DOOR_OPEN or DOOR_CLOSED */
uint8_t Door_GetState(void);

/* GPIO Port A Interrupt Service Routine (referenced in startup_ewarm.c) */
void GPIOPortA_Handler(void);

#endif /* DOOR_H_ */
