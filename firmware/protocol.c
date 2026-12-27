/******************************************************************************
 * File: protocol.c
 * Module: Protocol Parser — APP Layer
 * Description: Parses ASCII command lines from the mobile app
 ******************************************************************************/

#include "protocol.h"

/*
 * Returns pointer to the character after `prefix` if `line` starts with
 * `prefix`, or 0 (NULL) otherwise.
 */
static const char *StartsWith(const char *line, const char *prefix)
{
    if (line == 0 || prefix == 0)
    {
        return 0;
    }
    while (*prefix != '\0')
    {
        if (*line != *prefix)
        {
            return 0;
        }
        line++;
        prefix++;
    }
    return line;
}

/*
 * Accepts exact single-character "0" or "1". Returns 0 or 1, or -1 if invalid.
 */
static int16_t ParseBit(const char *text)
{
    if ((text[0] == '0' || text[0] == '1') && text[1] == '\0')
    {
        return (int16_t)(text[0] - '0');
    }
    return -1;
}

/*
 * Accepts optional '-' followed by 1..3 decimal digits (-999 .. 999).
 * Returns 1 on valid integer and writes *value; returns 0 otherwise.
 */
static uint8_t ParseWholeNumber(const char *text, int16_t *value)
{
    int16_t sign = 1;
    int16_t result = 0;
    uint8_t digits = 0U;

    if (*text == '-')
    {
        sign = -1;
        text++;
    }

    while (*text != '\0')
    {
        if (*text < '0' || *text > '9' || digits == 3U)
        {
            return 0U;
        }
        result = (int16_t)(result * 10 + (*text - '0'));
        digits++;
        text++;
    }

    if (digits == 0U)
    {
        return 0U;
    }

    *value = (int16_t)(sign * result);
    return 1U;
}

Command Protocol_Parse(const char *line)
{
    Command cmd = {CMD_UNKNOWN, 0};
    const char *rest;

    if ((rest = StartsWith(line, "LAMP:")) != 0)
    {
        cmd.value = ParseBit(rest);
        cmd.type = (cmd.value >= 0) ? CMD_LAMP : CMD_UNKNOWN;
    }
    else if ((rest = StartsWith(line, "PLUG:")) != 0)
    {
        cmd.value = ParseBit(rest);
        cmd.type = (cmd.value >= 0) ? CMD_PLUG : CMD_UNKNOWN;
    }
    else if ((rest = StartsWith(line, "LIMIT:")) != 0)
    {
        if (ParseWholeNumber(rest, &cmd.value))
        {
            cmd.type = CMD_LIMIT;
        }
    }
    else if ((rest = StartsWith(line, "STATUS?")) != 0 && *rest == '\0')
    {
        cmd.type = CMD_STATUS;
    }

    if (cmd.type == CMD_UNKNOWN)
    {
        cmd.value = 0;
    }
    return cmd;
}
