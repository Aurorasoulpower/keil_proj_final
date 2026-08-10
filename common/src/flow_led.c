/**
 * @file    flow_led.c
 * @brief   LED 状态机实现。
 *          用函数指针表驱动状态机，主循环不写 switch。
 *          作业5实现。
 */
#include "flow_led.h"
#include "led.h"

/* ================================================================
 * 全局变量
 * ================================================================ */

/* 当前状态，由各运行函数内部修改以完成状态切换 */
static flow_led_state_t current_state;

/* ================================================================
 * 各状态运行函数声明（static，仅本文件内可见）
 * ================================================================ */
static void state_idle_run(void);
static void state_running_run(void);
static void state_alarm_run(void);

/* ================================================================
 * 函数指针表（核心）
 * ================================================================
 * 用枚举值做下标，主循环只做 state_table[current_state]()，
 * 不写 switch。
 */
static const flow_led_state_func state_table[] = {
    [STATE_IDLE]    = state_idle_run,
    [STATE_RUNNING] = state_running_run,
    [STATE_ALARM]   = state_alarm_run,
    [STATE_COUNT]   = NULL              /* 哨兵，不应被调用 */
};

/* ================================================================
 * 对外接口
 * ================================================================ */

/* TODO: 初始化状态机，设置起始状态 */
void flow_led_init(void)
{
    current_state = STATE_IDLE;  /* 初始状态为待机 */
}

void flow_led_set_state(flow_led_state_t state)
{
    current_state = state;
}

/* TODO: 主循环：查表 → 调函数，不写 switch */
void flow_led_run(void)
{
    if (current_state < STATE_COUNT && state_table[current_state] != NULL)
        state_table[current_state]();    // 直接 O(1) 查表，一行足矣
}

/* ================================================================
 * 各状态运行函数
 * ================================================================
 * 每个函数中完成当前状态要做的事（控制 LED 显示），
 * 并在条件满足时修改 current_state 切换到下一状态。
 */

/* TODO: 待机状态 — LED 全灭 */
static void state_idle_run(void)
{
    led_off(LED1_PIN | LED2_PIN | LED3_PIN | LED4_PIN);  /* 全灭 */
}

/* TODO: 运行状态 — 流水灯 */
static void state_running_run(void)
{
        static const uint8_t led_pins[] = {LED1_PIN, LED2_PIN, LED3_PIN, LED4_PIN};

    for(uint8_t i = 0 ; i < 4U ; i++)
    {
        led_on(led_pins[i]);
        HAL_Delay(100U);
        led_off(led_pins[i]);
        HAL_Delay(100U);

    }
}

/* TODO: 报警状态 — 快闪 */
static void state_alarm_run(void)
{
    led_on(LED1_PIN | LED2_PIN | LED3_PIN | LED4_PIN);  /* 全亮 */
    HAL_Delay(50U);   /* 延时 50ms */

    led_off(LED1_PIN | LED2_PIN | LED3_PIN | LED4_PIN);    
    HAL_Delay(50U);
}
