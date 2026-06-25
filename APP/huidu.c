#include <huidu.h>
#include <CAR.h>
#include "fun.h"   // 为了使用 Road[], Init_Road()

// ====================== 全局变量定义 ======================
uint32_t system_time_ms = 0;
uint32_t last_white_increment_time = 0;
uint8_t white_count = 0;
uint16_t NORMAL_SPEED = 30;   // 基础速度，可根据实际调整

// ====================== 内部状态变量 ======================
static uint8_t white_conti_count = 0;  // 连续全白帧计数
static uint8_t prev_is_white = 0;      // 上一帧全白状态
static TrackState_t track_state = TRACKING;  // 循迹状态机
static int last_scan_value = 0;        // 定时器存好的扫描结果

// ====================== 全白前进距离阈值（编码器脉冲数）======================
// 根据实际赛道调整：数值越大前进越远
#define FORWARD_DISTANCE  250

// ====================== 函数实现 ======================

/**
  * @brief  读取8路灰度传感器，返回8位掩码
  *         检测到黑线=1，未检测到=0
  *         全白(无黑线)=0，全黑=255
  */
int huidu_Scan(void)
{
    int value = 0;
    if (R4_level() == GPIO_PIN_RESET) value += 1;    // 右4：bit0
    if (R3_level() == GPIO_PIN_RESET) value += 2;    // 右3：bit1
    if (R2_level() == GPIO_PIN_RESET) value += 4;    // 右2：bit2
    if (R1_level() == GPIO_PIN_RESET) value += 8;    // 右1：bit3
    if (L1_level() == GPIO_PIN_RESET) value += 16;   // 左1：bit4
    if (L2_level() == GPIO_PIN_RESET) value += 32;   // 左2：bit5
    if (L3_level() == GPIO_PIN_RESET) value += 64;   // 左3：bit6
    if (L4_level() == GPIO_PIN_RESET) value += 128;  // 左4：bit7
    return value;
}

/**
  * @brief  定时器调用：每10ms扫描一次传感器，存入全局
  *         在 HAL_TIM_PeriodElapsedCallback 中调用
  */
void huidu_TimerScan(void)
{
    last_scan_value = huidu_Scan();
}

/**
  * @brief  判断是否连续3帧全白（防误判）
  * @retval 1=确认全白，0=非全白
  */
uint8_t is_white(void)
{
    if (last_scan_value == 0) {
        white_conti_count++;
        if (white_conti_count >= 50) {
            return 1;
        }
    } else {
        white_conti_count = 0;
    }
    return 0;
}

/**
  * @brief  循迹主函数
  *         正常循迹：分档差速，相邻档位速度差不超过25%
  *         全白处理：前进一段距离 → 原地左转 → 找到线后恢复循迹
  */
void huidu_GO(void)
{
    int current_scan = last_scan_value;  // 直接用定时器存好的结果
    uint8_t current_is_white = is_white();

    // ==================== 全白检测：上升沿触发 + 5秒防抖 ====================
    if (current_is_white && !prev_is_white) {
        if (system_time_ms - last_white_increment_time >= 5000) {
            white_count++;
            last_white_increment_time = system_time_ms;
        }
    }
    prev_is_white = current_is_white;

    // ==================== 状态机：全白处理 ====================
    if (track_state != TRACKING) {
        if (track_state == GO_FORWARD) {
            // 全白后前进一段距离
            if (Road[2] < FORWARD_DISTANCE) {
                CAR_GO(NORMAL_SPEED * 2 / 3, NORMAL_SPEED * 2 / 3);  // 前进，速度稍慢
            } else {
                // 前进距离够了，切换到左转状态
                track_state = TURN_LEFT;
                Init_Road();  // 清零里程，用于左转计时
            }
            return;  // 不执行下面的循迹逻辑
        }
        else if (track_state == TURN_LEFT) {
            // 原地左转，直到检测到黑线
            if (current_scan == 0) {
                // 还没找到线，继续左转
                CAR_GO(10, -10);  // 原地左转
            } else {
                // 找到线了，恢复正常循迹
                track_state = TRACKING;
            }
            return;
        }
    }

    // ==================== 正常循迹：检测到全白时触发状态机 ====================
    if (current_scan == 0 && track_state == TRACKING) {
        // 全白，进入前进状态
        track_state = GO_FORWARD;
        Init_Road();  // 清零里程
        return;
    }

    // ==================== 正常循迹：分档差速 ====================
    // 速度比例设计原则：相邻档位差值 ≤ 25%，过渡平滑
    //
    //   传感器位置    │  左轮  │  右轮  │  说明
    //   ─────────────┼────────┼────────┼──────────
    //   L4(128)      │   50%  │  100%  │  左偏严重
    //   L3(64)       │   65%  │  100%  │  左偏中等
    //   L2(32)       │   80%  │  100%  │  左偏轻微
    //   L1+M(24)     │  100%  │  100%  │  居中
    //   R1(8)        │  100%  │   80%  │  右偏轻微
    //   R2(4)        │  100%  │   65%  │  右偏中等
    //   R3(2)        │  100%  │   50%  │  右偏严重

    int CAR_L, CAR_R;

    if (current_scan == 128 || current_scan == 192) {
        // L4：左偏严重
        CAR_L = NORMAL_SPEED / 2;
        CAR_R = NORMAL_SPEED;
    }
    else if (current_scan == 224) {
        // L4+L3：左偏很严重
        CAR_L = NORMAL_SPEED / 2;
        CAR_R = NORMAL_SPEED;
    }
    else if (current_scan == 64 || current_scan == 96) {
        // L3：左偏中等
        CAR_L = NORMAL_SPEED * 13 / 20;   // 65%
        CAR_R = NORMAL_SPEED;
    }
    else if (current_scan == 32 || current_scan == 48) {
        // L2：左偏轻微
        CAR_L = NORMAL_SPEED * 4 / 5;     // 80%
        CAR_R = NORMAL_SPEED;
    }
    else if (current_scan == 16 || current_scan == 24 || current_scan == 56) {
        // L1/M：居中
        CAR_L = NORMAL_SPEED;
        CAR_R = NORMAL_SPEED;
    }
    else if (current_scan == 12 || current_scan == 8) {
        // R1：右偏轻微
        CAR_L = NORMAL_SPEED;
        CAR_R = NORMAL_SPEED * 4 / 5;     // 80%
    }
    else if (current_scan == 28) {
        // R1+R2：右偏中等
        CAR_L = NORMAL_SPEED;
        CAR_R = NORMAL_SPEED * 13 / 20;   // 65%
    }
    else if (current_scan == 6 || current_scan == 4) {
        // R2：右偏中等
        CAR_L = NORMAL_SPEED;
        CAR_R = NORMAL_SPEED * 13 / 20;   // 65%
    }
    else if (current_scan == 14) {
        // R2+R3：右偏严重
        CAR_L = NORMAL_SPEED;
        CAR_R = NORMAL_SPEED / 2;
    }
    else if (current_scan == 3 || current_scan == 2 || current_scan == 7 || current_scan == 1) {
        // R3/R4：右偏严重
        CAR_L = NORMAL_SPEED;
        CAR_R = NORMAL_SPEED / 2;
    }
    else if (current_scan == 240 || current_scan == 120 || current_scan == 60 || current_scan == 30) {
        // 双边检测：轻微偏移
        CAR_L = NORMAL_SPEED * 9 / 10;
        CAR_R = NORMAL_SPEED;
    }
    else if (current_scan == 15) {
        // 双边检测：轻微右偏
        CAR_L = NORMAL_SPEED;
        CAR_R = NORMAL_SPEED * 9 / 10;
    }
    else {
        // 其他情况：直行
        CAR_L = NORMAL_SPEED;
        CAR_R = NORMAL_SPEED;
    }

    CAR_GO(CAR_L, CAR_R);
}
