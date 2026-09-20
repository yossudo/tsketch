/*
 * ts_time.c
 *
 *  Created on: 2026/05/04
 *      Author: yoshi
 */


#include "tk/tkernel.h"
#include "ts_time.h"

static uint32_t s_start_ms = 0;

void ts_time_init(void)
{
    SYSTIM tim;
    tk_get_tim(&tim);
    s_start_ms = (uint32_t)tim.lo;
}

uint32_t millis(void)
{
    SYSTIM tim;
    tk_get_tim(&tim);
    return (uint32_t)((uint32_t)tim.lo - s_start_ms);
}

void delay(uint32_t ms)
{
    tk_dly_tsk((RELTIM)ms);
}

void delayMicroseconds(uint32_t us)
{
    volatile uint32_t n;

    while (us--) {

        for (n = 0; n < 50; n++) {
            __asm volatile ("nop");
        }
    }
}
