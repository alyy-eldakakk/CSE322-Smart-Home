/******************************************************************************
 * File: app.c
 * Module: Application Logic — APP Layer
 * Description: Executes commands, formats telemetry, evaluates alarm state
 ******************************************************************************/

#include "app.h"
#include "protocol.h"
#include "relay.h"
#include "door.h"
#include "bluetooth.h"

static int16_t limitC = APP_DEFAULT_LIMIT;  /* Limit in whole degrees C      */
static int16_t lastTemp = 0;                /* Last reading in tenths of C   */
static uint8_t alarmOn = 0U;                /* 1 if lastTemp > limitC * 10   */
static uint8_t door = DOOR_CLOSED;          /* DOOR_OPEN or DOOR_CLOSED      */

static char *CopyText(char *dst, const char *src)
{
    while (*src != '\0')
    {
        *dst = *src;
        dst++;
        src++;
    }
    *dst = '\0';
    return dst;
}

static void SendKeyValue(const char *key, const char *value)
{
    char msg[BT_LINE_MAX + 8U];
    CopyText(CopyText(msg, key), value);
    BT_SendLine(msg);
}

static void IntToText(int16_t value, char *out)
{
    char temp[6];
    uint8_t i = 0U;
    uint8_t j = 0U;
    uint16_t mag;

    if (value < 0)
    {
        out[j++] = '-';
        mag = (uint16_t)(-(int32_t)value);
    }
    else
    {
        mag = (uint16_t)value;
    }

    do
    {
        temp[i++] = (char)('0' + (mag % 10U));
        mag = (uint16_t)(mag / 10U);
    } while (mag > 0U);

    while (i > 0U)
    {
        out[j++] = temp[--i];
    }
    out[j] = '\0';
}

/*
 * Alarm = 1 strictly above limit (lastTemp > limitC * 10),
 * Alarm = 0 when temperature returns to limit or below.
 * Sends ALARM:1 or ALARM:0 whenever the alarm state transitions.
 */
static void UpdateAlarm(void)
{
    uint8_t newAlarm = (lastTemp > (int16_t)(limitC * 10)) ? 1U : 0U;

    if (newAlarm != alarmOn)
    {
        alarmOn = newAlarm;
        BT_SendLine((alarmOn != 0U) ? "ALARM:1" : "ALARM:0");
    }
}

void App_Init(uint8_t doorState)
{
    limitC = APP_DEFAULT_LIMIT;
    lastTemp = 0;
    alarmOn = 0U;
    door = doorState;
}

void App_FormatTenths(int16_t tenths, char *out)
{
    char *p = out;
    uint16_t mag;

    if (tenths < 0)
    {
        *p++ = '-';
        mag = (uint16_t)(-(int32_t)tenths);
    }
    else
    {
        mag = (uint16_t)tenths;
    }

    IntToText((int16_t)(mag / 10U), p);
    while (*p != '\0')
    {
        p++;
    }
    *p++ = '.';
    *p++ = (char)('0' + (mag % 10U));
    *p = '\0';
}

void App_HandleLine(const char *line)
{
    Command cmd = Protocol_Parse(line);
    char text[12];

    switch (cmd.type)
    {
        case CMD_LAMP:
            Relay_Set(RELAY_LAMP, (uint8_t)cmd.value);
            SendKeyValue("ACK:", line);
            break;

        case CMD_PLUG:
            Relay_Set(RELAY_PLUG, (uint8_t)cmd.value);
            SendKeyValue("ACK:", line);
            break;

        case CMD_LIMIT:
            limitC = cmd.value;
            SendKeyValue("ACK:", line);
            UpdateAlarm();
            break;

        case CMD_STATUS:
            BT_SendLine(Relay_Get(RELAY_LAMP) ? "LAMP:1" : "LAMP:0");
            BT_SendLine(Relay_Get(RELAY_PLUG) ? "PLUG:1" : "PLUG:0");
            BT_SendLine((door == DOOR_OPEN) ? "DOOR:OPEN" : "DOOR:CLOSED");
            App_FormatTenths(lastTemp, text);
            SendKeyValue("TEMP:", text);
            BT_SendLine((alarmOn != 0U) ? "ALARM:1" : "ALARM:0");
            break;

        default:
            SendKeyValue("ERR:", line);
            break;
    }
}

void App_OnDoorChange(uint8_t doorState)
{
    door = doorState;
    BT_SendLine((door == DOOR_OPEN) ? "DOOR:OPEN" : "DOOR:CLOSED");
}

void App_OnTemperature(int16_t tempTenths)
{
    char text[12];

    lastTemp = tempTenths;
    App_FormatTenths(tempTenths, text);
    SendKeyValue("TEMP:", text);
    UpdateAlarm();
}

uint8_t App_GetAlarm(void)
{
    return alarmOn;
}

int16_t App_GetLimit(void)
{
    return limitC;
}
