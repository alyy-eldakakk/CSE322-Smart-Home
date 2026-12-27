/******************************************************************************
 * File: bluetooth.h
 * Module: Bluetooth HAL (HC-05 over UART1)
 * Description: Non-blocking newline-delimited ASCII line reader and writer
 ******************************************************************************/

#ifndef BLUETOOTH_H_
#define BLUETOOTH_H_

#include <stdint.h>

#define BT_LINE_MAX     32U     /* Max command length including '\0' */

/* Initializes UART1 at 9600 baud 8N1 with RX ring buffer interrupt */
void BT_Init(void);

/* Sends null-terminated text followed by '\n' */
void BT_SendLine(const char *text);

/*
 * Non-blocking line assembler from UART1 ring buffer.
 * - Ignores '\r' so both "\n" and "\r\n" endings work cleanly.
 * - Drops overlong lines safely without buffer overflow.
 * - Returns 1 and writes null-terminated string into `out` when a full
 *   non-empty line is received; returns 0 otherwise.
 */
uint8_t BT_ReadLine(char *out);

#endif /* BLUETOOTH_H_ */
