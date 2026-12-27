/******************************************************************************
 * File: bluetooth.c
 * Module: Bluetooth HAL (HC-05 over UART1)
 * Description: Non-blocking newline-delimited ASCII line reader and writer
 ******************************************************************************/

#include "bluetooth.h"
#include "uart1.h"

static char lineBuffer[BT_LINE_MAX];
static uint8_t lineLength = 0U;
static uint8_t dropping = 0U;

void BT_Init(void)
{
    UART1_Init();
    lineLength = 0U;
    dropping = 0U;
}

void BT_SendLine(const char *text)
{
    UART1_SendString(text);
    UART1_SendChar('\n');
}

uint8_t BT_ReadLine(char *out)
{
    char c;
    uint8_t i;

    while (UART1_IsDataAvailable())
    {
        c = UART1_ReadChar();

        if (c == '\r')
        {
            continue;
        }

        if (c == '\n')
        {
            if (dropping != 0U)
            {
                dropping = 0U;
                lineLength = 0U;
                continue;
            }
            if (lineLength == 0U)
            {
                continue;
            }

            for (i = 0U; i < lineLength; i++)
            {
                out[i] = lineBuffer[i];
            }
            out[lineLength] = '\0';
            lineLength = 0U;
            return 1U;
        }

        if (dropping != 0U)
        {
            continue;
        }

        if (lineLength < (BT_LINE_MAX - 1U))
        {
            lineBuffer[lineLength] = c;
            lineLength++;
        }
        else
        {
            dropping = 1U;
        }
    }

    return 0U;
}
