/*
 * ts_sketch.cpp
 *
 *  Created on: 2026/05/05
 *      Author: yoshi
 */


/* ユーザが書く関数（C++） */
void setup(void);
void loop(void);

/* Cから呼ばれるラッパ */
extern "C" void ts_call_setup(void)
{
    setup();
}

extern "C" void ts_call_loop(void)
{
    loop();
}

