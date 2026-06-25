#ifndef __CAR_H__
#define __CAR_H__

#include "main.h"
#include "tim.h"
#include "gpio.h"

#define AIN1_ON(); HAL_GPIO_WritePin(AIN1_GPIO_Port,AIN1_Pin, GPIO_PIN_RESET);
#define AIN2_ON(); HAL_GPIO_WritePin(AIN2_GPIO_Port,AIN2_Pin, GPIO_PIN_RESET);
#define AIN1_OFF(); HAL_GPIO_WritePin(AIN1_GPIO_Port,AIN1_Pin, GPIO_PIN_SET);
#define AIN2_OFF(); HAL_GPIO_WritePin(AIN2_GPIO_Port,AIN2_Pin, GPIO_PIN_SET);

#define BIN1_ON(); HAL_GPIO_WritePin(BIN1_GPIO_Port,BIN1_Pin, GPIO_PIN_RESET);
#define BIN2_ON(); HAL_GPIO_WritePin(BIN2_GPIO_Port,BIN2_Pin, GPIO_PIN_RESET);
#define BIN1_OFF(); HAL_GPIO_WritePin(BIN1_GPIO_Port,BIN1_Pin, GPIO_PIN_SET);
#define BIN2_OFF(); HAL_GPIO_WritePin(BIN2_GPIO_Port,BIN2_Pin, GPIO_PIN_SET);

void CAR_GO(int L,int R);



#endif

