/*
 * app_main.c
 *
 *  Created on: 2026/05/04
 *      Author: yoshi
 */

#include "ts.h"

/* app_main.c */



static void tsketch_task(INT stacd, void *exinf)
{
    (void) stacd;
    (void) exinf;

    ts_call_setup();

    while (1)
    {
        ts_call_loop();
    }
}

EXPORT INT usermain(void)
{

    ts_time_init();


    T_CTSK ctsk;
    ID tskid;

    ctsk.exinf   = NULL;
    ctsk.tskatr  = TA_HLNG | TA_RNG0;
    ctsk.task    = tsketch_task;
    ctsk.itskpri = 10;
    ctsk.stksz   = 2048;

    tskid = tk_cre_tsk(&ctsk);
    if (tskid > 0)
    {
        tk_sta_tsk(tskid, 0);
    }

    tk_slp_tsk(TMO_FEVR);

    return 0;
}
