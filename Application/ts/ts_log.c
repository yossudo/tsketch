/*
 * ts_log.c
 *
 *  Created on: 2026/05/04
 *      Author: yoshi
 */

#include "ts_log.h"

#include "../SEGGER_RTT/SEGGER_RTT.h"
#include <stdio.h>
#include "ts_time.h"

void ts_log_printf(const char *level,
                   const char *tag,
                   const char *fmt,
                   ...)
{
    char msg[128];
    char line[160];

    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);

    if (n <= 0) return;

    int m = snprintf(line, sizeof(line),
                     "[%6lu][%s][%s] %s\n",
                     millis(), level, tag, msg);

    if (m <= 0) return;

    SEGGER_RTT_WriteString(0, line);
}
