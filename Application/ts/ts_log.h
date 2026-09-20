/*
 * ts_log.h
 *
 *  Created on: 2026/05/04
 *      Author: yoshi
 */

#ifndef TS_TS_LOG_H_
#define TS_TS_LOG_H_


#ifdef __cplusplus
extern "C" {
#endif

#include <stdarg.h>

/* ログレベル */
#define TS_LOG_LEVEL_ERROR 0
#define TS_LOG_LEVEL_WARN  1
#define TS_LOG_LEVEL_INFO  2
#define TS_LOG_LEVEL_DEBUG 3

#ifndef TS_LOG_LEVEL
#define TS_LOG_LEVEL TS_LOG_LEVEL_INFO
//#define TS_LOG_LEVEL TS_LOG_LEVEL_DEBUG
#endif

/* 内部関数 */
void ts_log_printf(const char *level,
                   const char *tag,
                   const char *fmt,
                   ...);

/* マクロ */
#define TS_LOGE(tag, fmt, ...) \
    do { if (TS_LOG_LEVEL >= TS_LOG_LEVEL_ERROR) \
        ts_log_printf("E", tag, fmt, ##__VA_ARGS__); } while (0)

#define TS_LOGW(tag, fmt, ...) \
    do { if (TS_LOG_LEVEL >= TS_LOG_LEVEL_WARN) \
        ts_log_printf("W", tag, fmt, ##__VA_ARGS__); } while (0)

#define TS_LOGI(tag, fmt, ...) \
    do { if (TS_LOG_LEVEL >= TS_LOG_LEVEL_INFO) \
        ts_log_printf("I", tag, fmt, ##__VA_ARGS__); } while (0)

#define TS_LOGD(tag, fmt, ...) \
    do { if (TS_LOG_LEVEL >= TS_LOG_LEVEL_DEBUG) \
        ts_log_printf("D", tag, fmt, ##__VA_ARGS__); } while (0)


#ifdef __cplusplus
}
#endif


#endif /* TS_TS_LOG_H_ */
