/*
 * ts_time.h
 *
 *  Created on: 2026/05/04
 *      Author: yoshi
 */

#ifndef TS_TS_TIME_H_
#define TS_TS_TIME_H_


#include <stdint.h>
#include "tk/tkernel.h"
#ifdef __cplusplus
extern "C" {
#endif

IMPORT void ts_time_init(void);
IMPORT uint32_t millis(void);
IMPORT void delay(uint32_t ms);
IMPORT void delayMicroseconds(uint32_t us);

#ifdef __cplusplus
}
#endif

#endif /* TS_TS_TIME_H_ */
