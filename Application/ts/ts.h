/*
 * ts.h
 *
 *  Created on: 2026/05/05
 *      Author: yoshi
 */

#ifndef TS_TS_H_
#define TS_TS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include "tk/tkernel.h"


/* Core / GPIO / Time / Log */
#include "ts_gpio.h"
#include "ts_time.h"
#include "ts_log.h"
#include "ts_sketch.h"

#ifdef __cplusplus
}
#endif

/*
 * C++ optional components
 */
#ifdef __cplusplus
#include "ts_kernel.hpp"
#include "ts_button.hpp"
#include "ts_wire.hpp"
#include "ts_mpu6886.hpp"

#endif


#endif /* TS_TS_H_ */
