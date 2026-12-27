/******************************************************************************
 * File: uart1.h
 * Module: UART1 (Universal Asynchronous Receiver/Transmitter) — MCAL
 * Description: Interrupt-driven UART1 driver on PB0 (U1Rx) and PB1 (U1Tx)
 *              at 9600 baud, 8N1, 16 MHz system clock, with 64-byte ring buffer.
 ******************************************************************************/

#ifndef UART1_H_
#define UART1_H_

#include <stdint.h>

#define UART1_RX_BUFFER_SIZE    128U

/* Configures UART1 (PB0=U1Rx, PB1=U1Tx) at 9600 baud 8N1 with RX interrupt */
void UART1_Init(void);

/* Blocking single-byte transmit */
void UART1_SendChar(char data);

/* Blocking null-terminated string transmit */
void UART1_SendString(const char *str);

/* Returns 1 if at least one received byte is waiting in the ring buffer */
uint8_t UART1_IsDataAvailable(void);

/* Pops and returns the oldest byte from the ring buffer */
char UART1_ReadChar(void);

/* UART1 Interrupt Service Routine (referenced in startup_ewarm.c) */
void UART1_Handler(void);

#endif /* UART1_H_ */
