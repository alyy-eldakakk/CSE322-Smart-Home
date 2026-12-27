/******************************************************************************
 * File: protocol.h
 * Module: Protocol Parser — APP Layer
 * Description: Parses ASCII command lines from the mobile app into structured
 *              Command objects. Pure C logic (no hardware register access).
 ******************************************************************************/

#ifndef PROTOCOL_H_
#define PROTOCOL_H_

#include <stdint.h>

typedef enum
{
    CMD_LAMP,       /* "LAMP:1" or "LAMP:0" */
    CMD_PLUG,       /* "PLUG:1" or "PLUG:0" */
    CMD_LIMIT,      /* "LIMIT:<whole_number>", e.g. "LIMIT:30", "LIMIT:-5" */
    CMD_STATUS,     /* "STATUS?" */
    CMD_UNKNOWN     /* Any unrecognized or malformed line */
} CommandType;

typedef struct
{
    CommandType type;
    int16_t value;
} Command;

/* Parses a null-terminated line (without '\r' or '\n') */
Command Protocol_Parse(const char *line);

#endif /* PROTOCOL_H_ */
