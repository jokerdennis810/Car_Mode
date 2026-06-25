#ifndef FUN_H
#define FUN_H

#include "main.h"
#include "OLED.h"
#include "tim.h"
#include "CAR.h"
#include "pid.h"
#include "usart.h"
#include "usart_DMA_IT.h"
#include "stdio.h"
#include "led.h"
#include "huidu.h"

void Led_ON(uint8_t Led_Flag);
void Buzzer_ON(uint8_t Buzzer_Flag);
void key_scan(void);
void Encoding_Display(void);
void Pid_Display(void);
void TaskDeal(void);
void OLED_Show(void);
void Init_Road(void);//??????,????????


extern int32_t Encording[2];
extern int32_t Road[3];
extern uint8_t ENCOR_Flag;
extern int32_t Speed[2] ;            
extern uint8_t Led_Flag;
extern uint8_t Buzzer_Flag;

extern uint8_t led;  //led??
extern uint8_t buzz;   //?????

extern float SpeedA_Filtered ;
extern float SpeedB_Filtered ;



#endif

