#ifndef __HUIDU_H__
#define __HUIDU_H__
#include <main.h>

// ====================== 灰度传感器引脚定义 ======================
#define L4_level() HAL_GPIO_ReadPin(L4_GPIO_Port, L4_Pin)
#define L3_level() HAL_GPIO_ReadPin(L3_GPIO_Port, L3_Pin)
#define L2_level() HAL_GPIO_ReadPin(L2_GPIO_Port, L2_Pin)
#define L1_level() HAL_GPIO_ReadPin(L1_GPIO_Port, L1_Pin)
#define R4_level() HAL_GPIO_ReadPin(R4_GPIO_Port, R4_Pin)
#define R3_level() HAL_GPIO_ReadPin(R3_GPIO_Port, R3_Pin)
#define R2_level() HAL_GPIO_ReadPin(R2_GPIO_Port, R2_Pin)
#define R1_level() HAL_GPIO_ReadPin(R1_GPIO_Port, R1_Pin)
#define M_level()  HAL_GPIO_ReadPin(M_GPIO_Port, M_Pin)

// ====================== 全局变量声明 ======================
extern uint32_t system_time_ms;          // 系统毫秒计时（fun.c定时器递增）
extern uint32_t last_white_increment_time; // 上次全白计数时刻

extern uint8_t white_count;              // 全白扫描次数计数
extern uint16_t NORMAL_SPEED;            // 基础循迹速度

// ====================== 循迹状态枚举 ======================
typedef enum {
    TRACKING,       // 正常循迹
    GO_FORWARD,     // 全白后前进一段距离
    TURN_LEFT       // 前进完成后原地左转，等待找到线
} TrackState_t;

// ====================== 函数声明 ======================
int  huidu_Scan(void);           // 读取灰度传感器原始值
void huidu_TimerScan(void);      // 定时器调用：每10ms扫描一次
uint8_t is_white(void);          // 判断是否连续全白
void huidu_GO(void);             // 循迹主函数（含全白处理）

#endif
