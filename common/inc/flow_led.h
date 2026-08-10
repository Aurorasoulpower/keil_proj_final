/**
 * @file    flow_led.h
 * @brief   LED 状态机头文件。
 *          本文件提供状态枚举、函数指针类型与状态机对外接口。
 *          作业5：用函数指针表封装状态机，主循环只做"查表 → 调函数"。
 */
#ifndef FLOW_LED_H
#define FLOW_LED_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ================================================================
 * 状态枚举（至少 3 个状态 + 哨兵）
 * ================================================================ */
typedef enum
{
    STATE_IDLE = 0,        /* 待机：LED 全灭 */
    STATE_RUNNING = 1,     /* 运行：流水灯 */
    STATE_ALARM = 2,       /* 报警：快闪 */
    STATE_COUNT = 3        /* 哨兵，表示状态总数 */
} flow_led_state_t;

/* ================================================================
 * 状态运行函数指针类型
 * ================================================================
 * 每个状态对应一个 void(*)(void) 的运行函数，
 * 状态切换在运行函数内部通过修改当前状态完成。
 */
typedef void (*flow_led_state_func)(void);

void flow_led_set_state(flow_led_state_t state);


/* ================================================================
 * 对外接口
 * ================================================================ */
void flow_led_init(void);
void flow_led_run(void);

#ifdef __cplusplus
}
#endif

#endif /* FLOW_LED_H */
