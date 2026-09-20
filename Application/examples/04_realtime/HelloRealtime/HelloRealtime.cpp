/*
 * HelloRealtime.cpp
 *
 *  Created on: 2026/05/07
 *      Author: yoshi
 */

#include "ts/ts.h"

#define BUTTON_PIN BSP_IO_PORT_02_PIN_05

static TS_Button button(BUTTON_PIN, 30, 1000, 400);

static ID button_task_id;

/*
 * ボタン監視タスク
 * 5ms周期でボタンを監視する。
 */
static void button_task(INT stacd, void *exinf)
{
    (void)stacd;
    (void)exinf;

    TS_LOGI("BTN_TASK", "start");

    while (1) {
        button.update();

        if (button.clicked()) {
            TS_LOGI("BTN", "single click");
        }

        if (button.doubleClicked()) {
            TS_LOGI("BTN", "double click");
        }

        if (button.longPressed()) {
            TS_LOGI("BTN", "long press");
            //digitalToggle(LED_BUILTIN);
        }

        delay(5);
    }
}

void setup()
{
    ts_time_init();

    pinMode(LED_BUILTIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    button.begin();

    TS_LOGI("MAIN", "HelloRealtime start");

    T_CTSK ctsk;

    ctsk.exinf   = NULL;
    ctsk.tskatr  = TA_HLNG | TA_RNG0;
    ctsk.task    = (FP)button_task;
    ctsk.itskpri = 9;       // sketch taskより少し高めでもOK
    ctsk.stksz   = 2048;

    button_task_id = tk_cre_tsk(&ctsk);

    if (button_task_id > 0) {
        tk_sta_tsk(button_task_id, 0);
        TS_LOGI("MAIN", "button task started");
    } else {
        TS_LOGE("MAIN", "button task create failed: %d", button_task_id);
    }
}

void loop()
{
    digitalWrite(LED_BUILTIN, HIGH);
    TS_LOGI("LED", "ON");
    delay(500);

    digitalWrite(LED_BUILTIN, LOW);
    TS_LOGI("LED", "OFF");
    delay(500);
}


