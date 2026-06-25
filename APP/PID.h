#ifndef __PID_H__
#define __PID_H__

#include "main.h"
#include "CAR.h"
#include "fun.h"

void Pid_Display(void);
void PID_Init(void);

extern uint8_t PID_Speed_Flag;    // 速度PID标志位

// 速度PID变量
extern float SpeedTargetA, SpeedTargetB, SpeedActualA, SpeedActualB, SpeedOutA, SpeedOutB;
extern float SpeedAKp, SpeedAKi, SpeedAKd;   // A轮PID参数
extern float SpeedBKp, SpeedBKi, SpeedBKd;   // B轮PID参数
extern float SpeedErrorA0, SpeedErrorA1, SpeedErrorB0, SpeedErrorB1, SpeedErrorIntA, SpeedErrorIntB;

#endif
