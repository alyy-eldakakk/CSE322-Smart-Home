/******************************************************************************
 * File: systick.h
 * Module: SysTick (System Timer) — MCAL
 * Description: 1 ms interrupt time base + 1-second periodic flag (16 MHz clock)
 ******************************************************************************/

#ifndef SYSTICK_H_
#define SYSTICK_H_

#include <stdint.h>

#define SYSTICK_RELOAD_1MS      16000UL /* 16 MHz -> 16000 ticks = 1 ms */

/* Starts SysTick with a 1 ms interrupt. Enable global IRQs afterwards. */
void SysTick_Init(void);

/* Milliseconds elapsed since SysTick_Init() */
uint32_t Millis(void);

/* Returns 1 once every 1000 ms (auto-clears internal flag on read) */
uint8_t SysTick_SecondElapsed(void);

/* SysTick Interrupt Service Routine (referenced in startup_ewarm.c) */
void SystickHandler(void);

#endif /* SYSTICK_H_ */
