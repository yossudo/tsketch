#include "ts/ts.h"

#define BUTTON_PIN BSP_IO_PORT_02_PIN_05

static TS_Button button(BUTTON_PIN, 30, 1000, 400);

void setup(void)
{
    pinMode(LED_BUILTIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    button.begin();

    TS_LOGI("MAIN", "Button sample start");
}

void loop(void)
{
    button.update();

    if (button.clicked()) {
        TS_LOGI("BTN", "single click");
        digitalToggle(LED_BUILTIN);
    }

    if (button.doubleClicked()) {
        TS_LOGI("BTN", "double click");
    }

    if (button.longPressed()) {
        TS_LOGI("BTN", "long press");
    }

    delay(5);
}
