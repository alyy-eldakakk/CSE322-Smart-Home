/******************************************************************************
 * File: app.h
 * Module: Application Logic — APP Layer
 * Description: Executes parsed commands, formats outgoing Bluetooth telemetry,
 *              and evaluates the room temperature limit alarm.
 ******************************************************************************/

#ifndef APP_H_
#define APP_H_

#include <stdint.h>

#define APP_DEFAULT_LIMIT   30      /* Default temperature limit in °C */

/* Initializes application state with initial door state */
void App_Init(uint8_t doorState);

/* Processes one complete command line received from the mobile app */
void App_HandleLine(const char *line);

/* Transmits DOOR:OPEN or DOOR:CLOSED when debounced door state changes */
void App_OnDoorChange(uint8_t doorState);

/* Transmits TEMP:xx.x every second and ALARM:1/0 whenever alarm state changes */
void App_OnTemperature(int16_t tempTenths);

/* Formats tenths of °C into ASCII string (e.g. 275 -> "27.5", -12 -> "-1.2") */
void App_FormatTenths(int16_t tenths, char *out);

/* State accessors */
uint8_t App_GetAlarm(void);
int16_t App_GetLimit(void);

#endif /* APP_H_ */
