#include "fun.h"

// ====================== 全局变量定义 ======================
// 速度滤波静态变量，仅初始化一次，用于电机速度平滑处理
float SpeedA_Filtered = 0;
float SpeedB_Filtered = 0;
// 速度滤波系数：0~1，数值越小越平滑，响应越慢；数值越大响应越快，震动越大
#define SPEED_FILTER_ALPHA 0.2f

uint8_t key_B1_scan = 0;      // 按键B1按下次数计数（选择题目：1=第一问，2=第二问，3=第三问，4=第四问）
uint8_t key_B2_scan = 1;      // 按键B2按下次数计数（紧急停车）
uint8_t key_B3_scan = 0;      // 按键B3按下次数计数（触发运行选中的题目）

uint8_t key_scan_flag = 1;    // 按键扫描使能标志位
uint8_t selected_topic = 0;   // 选中的题目编号（B1选择）
uint8_t run_topic_flag = 0;   // 题目运行标志（B3触发：1=运行，0=停止）

uint8_t timer_1s = 0;         // 定时器计时变量（10ms中断一次，用于0.5s声光计时）
uint8_t timer_ON_flag = 0;    // 声光计时使能标志：1=开始，0=停止

uint16_t K1_Num1 = 1;         // 第一问任务状态机标志位
uint16_t Ecor_Time_Flag = 0;  // 编码器计时标志位（40ms计算一次速度）
uint16_t Key_Num1_Flag = 1;   // 按键1状态辅助标志位

uint8_t K1_Num2 = 1;// 第二问任务状态机标志位：1=直行，2=转弯，3=直行，4=转弯，5=停车

extern uint32_t system_time_ms;


// ====================== 硬件驱动函数 ======================
/**
  * @brief  LED指示灯控制函数
  * @param  Led_Flag: 1=开启声光闪烁，0=关闭LED
  * @retval 无
  */
void Led_ON(uint8_t Led_Flag)
{
	if(Led_Flag)
	{
		// 计时使能时点亮LED，计时结束熄灭
			HAL_GPIO_WritePin(GPIOA,GPIO_PIN_8,GPIO_PIN_SET);
	}
	else
	{
		// 强制关闭LED
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_8,GPIO_PIN_RESET);
	}
}

/**
  * @brief  蜂鸣器控制函数
  * @param  Buzzer_Flag: 蜂鸣器使能标志
  * @retval 无
  */
void Buzzer_ON(uint8_t Buzzer_Flag)
{
	// 原蜂鸣器逻辑，与LED同步闪烁，当前已注释屏蔽
	if(Buzzer_Flag)
	{
			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_SET);   // 蜂鸣器响
	}
	else
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_RESET); // 停止
	}
}

// ====================== 传感器/编码器函数 ======================
int32_t Encoding[2];       // 当前编码器计数值 [0=右轮, 1=左轮]
int32_t Road[3] = {0};     // 行驶距离 [0=右轮, 1=左轮, 2=平均距离]
uint8_t ENCOR_Flag = 0;    // 40ms速度计算标志位：1=允许计算速度
int32_t Speed[2] = {0};    // 左右轮实时速度（40ms编码器脉冲增量）
static int32_t Last_Enc[2] = {0}; // 上一次编码器值（用于计算速度增量）


uint8_t Section_Flag = 0;
uint8_t Huidu_Flag = 0;//圈数
uint8_t Go_Flag = 0;

uint8_t white_flag = 0;

/**
  * @brief  OLED屏幕显示函数（调试用）
  * @retval 无
  */
void OLED_Show(void)
{
//	SpeedTargetA = 30;
//	SpeedTargetB = 30;

//	CAR_GO(0,0);
//	
//// 显示左右轮实时速度
//	OLED_Printf(0, 0 ,"V1:%.0f", Speed[0]);
//	OLED_Printf(0, 10,"V2:%.0f", Speed[1]);
	
	OLED_Printf(0,0,"SEC: %d ",Section_Flag);
	OLED_Printf(1,0,"Num: %d ",Huidu_Flag);
	
	OLED_Printf(3,0,"V1: %d ",Speed[0]);
	OLED_Printf(3,10,"V2: %d ",Speed[1]);
	
//	OLED_Printf(4,0,"White: %d ",white_count);  // 显示扫空次数
	
	OLED_Printf(4,0 ,"S1: %5d ",Road[0]);
	OLED_Printf(4,10,"S2: %5d ",Road[1]);
	OLED_Printf(5,8,"S3:%5d ",Road[2]);
	
	OLED_Printf(6,8,"wh:%d ",white_count);

	huidu_GO();
	




//if(white_count == 0)
//{
//    huidu_GO();
//}
//else if(white_count == 1)
//{
//    if(white_flag == 0)  // 只在第一次进入时初始化
//    {
//        Init_Road();
//        white_flag = 1;
//    }
//    if(Road[2] <= 140)
//        CAR_GO(10,10);
//    else if(Road[2] <= 440)
//        CAR_GO(2,12);
//    else
//        huidu_GO();       // 恢复循迹
//}
//else if(white_count == 2)
//{
//    if(white_flag == 1)  // 只在第一次进入时初始化
//    {
//        Init_Road();
//        white_flag = 2;
//    }
//    if(Road[2] <= 140)
//        CAR_GO(10,10);
//    else if(Road[2] <= 440)
//        CAR_GO(2,12);
//    else
//        huidu_GO();       // 恢复循迹
//}	
//else if(white_count == 3)
//{	
//	if(white_flag == 2)
//	{
//		Init_Road();
//		white_flag = 3;
//	}
//	
//    if(Road[2] <= 140)
//        CAR_GO(10,10);
//    else if(Road[2] <= 440)
//        CAR_GO(2,12);
//    else
//        huidu_GO();       // 恢复循迹
//}
//else if(white_count == 4)
//{	
//	if(white_flag == 3)
//	{
//		Init_Road();
//		white_flag = 4;
//	}
//	
//    if(Road[2] <= 140)
//        CAR_GO(10,10);
//    else if(Road[2] <= 440)
//        CAR_GO(2,12);
//    else
//        huidu_GO();       // 恢复循迹
//}
//else if(white_count == 5)
//{	
//	if(white_flag == 4)
//	{
//		Init_Road();
//		white_flag = 5;
//	}
//	
//    if(Road[2] <= 140)
//        CAR_GO(10,10);
//    else if(Road[2] <= 440)
//        CAR_GO(2,12);
//    else
//        huidu_GO();       // 恢复循迹
//}
//else if(white_count == 6)
//{	
//	if(white_flag == 5)
//	{
//		Init_Road();
//		white_flag = 6;
//	}
//	
//    if(Road[2] <= 140)
//        CAR_GO(10,10);
//    else if(Road[2] <= 440)
//        CAR_GO(2,12);
//    else
//        huidu_GO();       // 恢复循迹
//}
//else if(white_count == 7)
//{	
//	if(white_flag == 6)
//	{
//		Init_Road();
//		white_flag = 7;
//	}
//	
//    if(Road[2] <= 140)
//        CAR_GO(10,10);
//    else if(Road[2] <= 440)
//        CAR_GO(2,12);
//    else
//        huidu_GO();       // 恢复循迹
//}
//else if(white_count == 8)
//{	
//	if(white_flag == 7)
//	{
//		Init_Road();
//		white_flag = 8;
//	}
//	
//    if(Road[2] <= 140)
//        CAR_GO(10,10);
//    else if(Road[2] <= 440)
//        CAR_GO(2,12);
//    else
//       CAR_GO(2,2);       // 恢复循迹
//}
//else
//{
//	huidu_GO();
//}





//	BASE_SPEED = 11;
//	Section_Flag = 1;
//	
//	switch(Section_Flag)
//	{
//		case 1:  
//			// 任务1：循迹 + 过白线执行动作
//			if(white_count == 0)
//			{
//				BASE_SPEED = 10;
//				huidu_GO();	// 正常循迹
//			}
//			
//			// ==============================================
//			// ✅ 一扫描到白线（第一次）→ 立即初始化里程！
//			// ==============================================
//			
//			else if(white_count == 1)
//			{
//				// 刚进入白线时 → 只执行一次：清零里程
//				static uint8_t road_inited = 0;
//				if(road_inited == 0)
//				{
//					Init_Road();   // 碰到白线立刻清里程
////					road_inited = 1;
//				}

//				// 清零后开始走距离
//				if(Road[2] <= 200)
//				{
//					CAR_GO(15,15); 
//				}
//				else if(Road[2] <= 450)
//				{
//					CAR_GO(0,7);  
//				}
//				else
//				{
//					Section_Flag = 2;
//				}
//			}
//			break;

//		case 2:  
//			// 任务2：循迹 + 过白线执行动作
//			if(white_count == 1)
//			{
//				BASE_SPEED = 15;
//				huidu_GO();	// 正常循迹
//			}
//			// ==============================================
//			// ✅ 一扫描到白线（第一次）→ 立即初始化里程！
//			// ==============================================
//			else if(white_count == 2)
//			{
//				
//				
//				// 刚进入白线时 → 只执行一次：清零里程
//				static uint8_t road_inited = 0;
//				if(road_inited == 0)
//				{
//					Init_Road();   // 你要的：碰到白线立刻清里程
//					road_inited = 1;
//				}
//				
//				// 清零后开始走距离
//				if(Road[2] <= 200)
//				{
//					CAR_GO(15,15); 
//				}
//				else if(Road[2] <= 650)
//				{
//					CAR_GO(0,8);  
//				}
//				else
//				{
//					Section_Flag = 3;
//				}
//			}
//			break;
//			
//		case 3:  
//			// 任务3：循迹 + 过白线执行动作
//			if(white_count == 2)
//			{
//				huidu_GO();	// 正常循迹
//			}
//			// ==============================================
//			// ✅ 一扫描到白线（第一次）→ 立即初始化里程！
//			// ==============================================
//			else if(white_count == 3)
//			{	
//				// 刚进入白线时 → 只执行一次：清零里程
//				static uint8_t road_inited = 0;
//				if(road_inited == 0)
//				{
//					Init_Road();   // 你要的：碰到白线立刻清里程
//					road_inited = 1;
//				}

//				// 清零后开始走距离
//				if(Road[2] <= 200)
//				{
//					CAR_GO(15,15); 
//				}
//				else if(Road[2] <= 650)
//				{
//					CAR_GO(0,8);  
//				}
//				else
//				{
//					Section_Flag = 4;
//				}
//			}
//			break;
//		case 4:  
//			// 任务3：循迹 + 过白线执行动作
//			if(white_count == 4)
//			{
//				huidu_GO();	// 正常循迹
//			}
//			// ==============================================
//			// ✅ 一扫描到白线（第一次）→ 立即初始化里程！
//			// ==============================================
//			else if(white_count == 5)
//			{	
//				// 刚进入白线时 → 只执行一次：清零里程
//				static uint8_t road_inited = 0;
//				if(road_inited == 0)
//				{
//					Init_Road();   // 你要的：碰到白线立刻清里程
//					road_inited = 1;
//				}

//				// 清零后开始走距离
//				if(Road[2] <= 200)
//				{
//					CAR_GO(15,15); 
//				}
//				else if(Road[2] <= 650)
//				{
//					CAR_GO(0,8);  
//				}
//				else
//				{
//					Section_Flag = 4;
//				}
//			}
//			break;

//		default:
//			CAR_GO(0,0);
//			break;
//	}
//	
	
	





//	if(Go_Flag)
//	{
//		switch(Section_Flag)
//		{
//			case 0:{CAR_GO(0,0);}//停车
//			case 1:
//			{
//				if(sensorValue == 0)//如果扫空
//					{
//					}
//					else
//					{
//						huidu_GO();  //循迹
//					}				
//				break;
//			}
//			case 2:
//			{
//				break;
//			}
//			case 3:
//			{
//				break;
//			}
//			case 4:
//			{
//				break;
//			}
//			case 5:
//			{
//				break;
//			}
//			default:    // 其他状态
//					 CAR_GO(0, 0);
//						break;		
//		}
//	}
	
	
//	// 显示按键B1/B2按下次数
//	OLED_Printf(1,1,"K1:%d",key_B1_scan); 
//	OLED_Printf(1,6,"K2:%d",key_B2_scan); 
//	OLED_Printf(1,10,"Run:%d",run_topic_flag); 
//	OLED_Printf(2,6,"KN:%d",K1_Num1); 
	

	
	
	//串口输出数据DMA（PID未启用时注释掉）
// static char str[64];
//		str[0] = SpeedTargetA;
//    str[1] = SpeedActualA;
//    str[2] = SpeedOutA;
//		 int len = snprintf(str, sizeof(str), "%.0f, %.0f, %.0f\r\n", SpeedTargetB, SpeedActualB, SpeedOutB);
//		HAL_UART_Transmit_DMA(&huart1, (uint8_t*)str, len);

}

/**
  * @brief  编码器数据读取、速度/距离计算函数
  * @retval 无
  */
void Encoding_Display(void)
{
    // 读取TIM3/TIM4编码器计数值
    Encoding[0] = (int32_t)TIM3->CNT;
    Encoding[1] = (int32_t)TIM4->CNT;

    if(ENCOR_Flag)
    {
        // 计算编码器脉冲增量（当前值-上一次值）
        Speed[0] = Encoding[0] - Last_Enc[0];
        Speed[1] = Encoding[1] - Last_Enc[1];

        // 16位定时器溢出修正（防止数值跳变）
        if(Speed[0] > 32768)  Speed[0] -= 65536;
        if(Speed[0] < -32768) Speed[0] += 65536;
        if(Speed[1] > 32768)  Speed[1] -= 65536;
        if(Speed[1] < -32768) Speed[1] += 65536;
		
		// 一阶滤波，平滑速度数据
		SpeedA_Filtered = (1 - SPEED_FILTER_ALPHA) * SpeedA_Filtered + SPEED_FILTER_ALPHA * Speed[0];
		SpeedB_Filtered = (1 - SPEED_FILTER_ALPHA) * SpeedB_Filtered + SPEED_FILTER_ALPHA * Speed[1];
        
        // 累加行驶总距离
        Road[0] += Speed[0];
        Road[1] += Speed[1];
				Road[2]  = (Road[0] + Road[1])/2;

        // 更新上一次编码器值
        Last_Enc[0] = Encoding[0];
        Last_Enc[1] = Encoding[1];
        ENCOR_Flag = 0; // 清除速度计算标志
    }
}
void Init_Road(void) //编码器初始化，后面做题目可以用
{
		Road[0] = Road[1] = Road[2] = 0;
}


// ====================== 按键扫描函数 ======================
uint8_t B1_state = 0;      // 当前B1按键电平
uint8_t B1_last_state = 0; // 上一次B1按键电平
uint8_t B2_state = 0;      // 当前B2按键电平
uint8_t B2_last_state = 0; // 上一次B2按键电平
uint8_t B3_state = 0;      // 当前B3按键电平
uint8_t B3_last_state = 0; // 上一次B3按键电平
uint8_t key_debounce = 0;  // 按键消抖计时变量

/**
  * @brief  按键扫描+消抖函数（10ms调用一次）
  * @retval 无
  */
void key_scan()
{
	 // 按键消抖：未消抖完成时，不执行扫描
	 if(key_debounce > 0)
	 {
		 key_debounce--;
		 return;
	 }
		
	// 读取按键电平
	B1_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4 );
	B2_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5 );
  B3_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3 );

	// B1按键按下检测（下降沿触发）确定题号
	if(B1_state == 0 && B1_last_state == 1)
	{
		key_debounce = 3;  // 开启消抖
		
		Section_Flag ++;    // 按键次数+1
		// 循环计数：超过5次重置为1
		if(Section_Flag > 5) 
    {
      Section_Flag = 1;
    }
	}

	// B2按键按下检测：停车+关闭声光
	if(B2_state == 0 && B2_last_state == 1)
	{
		key_B2_scan ++;
		Go_Flag = 1;
	}
	
	// B3按键按下检测：开始运行
	if(B3_state == 0 && B3_last_state == 1)
	{
    key_debounce = 3;  // 开启消抖
		key_B3_scan ++;    // 按键次数+1
		run_topic_flag = 1; // 置位运行标志
		// 运行前重置里程和状态机
		Init_Road();
		K1_Num1 = 1;
		K1_Num2 = 1;
		timer_ON_flag = 0;
		timer_1s = 0;
	}

	// 更新按键历史电平
	B1_last_state = B1_state;
	B2_last_state = B2_state;
	B3_last_state = B3_state;
}

// ====================== 核心任务处理函数 ======================
/**
  * @brief  主逻辑任务处理（循迹、状态机、电机控制）
  * @retval 无
  */
void TaskDeal()       
{

	
}

// ====================== 定时器中断回调函数 ======================
/**
  * @brief  TIM2定时器中断（10ms中断一次）
  * @param  htim: 定时器句柄
  * @retval 无
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM2)
    {
			key_scan();   // 10ms扫描一次按键，保证消抖稳定

			system_time_ms++;

			// ============== 每10ms扫描一次灰度传感器 ==============
			huidu_TimerScan();

			
			Ecor_Time_Flag ++;
			if(Ecor_Time_Flag >= 4)// 编码器计时：40ms计算一次速度
			{
				ENCOR_Flag = 1;       // 使能速度计算
//				PID_Speed_Flag = 1;   // 使能速度PID
				Ecor_Time_Flag = 0;   // 重置计时
			}
    }
}
