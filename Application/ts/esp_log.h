/*
 * esp_log.h
 *
 *  Created on: 2026/05/14
 *      Author: yoshi
 */

#ifndef TS_ESP_LOG_H_
#define TS_ESP_LOG_H_

#include "ts.h"

#define ESP_LOGD(tag, fmt, ...) \
    TS_LOGD(tag, fmt, ##__VA_ARGS__)

#define ESP_LOGI(tag, fmt, ...) \
    TS_LOGI(tag, fmt, ##__VA_ARGS__)

#define ESP_LOGE(tag, fmt, ...) \
    TS_LOGE(tag, fmt, ##__VA_ARGS__)

#endif /* TS_ESP_LOG_H_ */
