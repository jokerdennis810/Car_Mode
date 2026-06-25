//#include "PID.h"


///*==================== PID 变量定义 ====================*/
//float TargetA, TargetB, ActualA, ActualB, OutA, OutB;	             //目标值，实际值，输出值
//float Kp = 0.3, Ki = 0.2, Kd = 0.1;					                             //比例系数，积分系数，微分系数
//float ErrorA0, ErrorA1,ErrorB0,ErrorB1, ErrorIntA, ErrorIntB;		   //本次误差，上次误差，误差积分

//uint8_t PID_Flag = 0;

//// PID初始化(上电执行一次)
//void PID_Init(void)
//{
//    // 清零状态，防止开机抖动
//    TargetA = 0;                               // 目标速度点
//    TargetB = 0;
//    ErrorA0 = ErrorA1 = 0;                     // 误差清零
//    ErrorB0 = ErrorB1 = 0;
//    ErrorIntA = ErrorIntB = 0;                 // 积分清零
//    OutA = OutB = 0;                           // 输出PWM清零
//}

//void Pid_Display()
//{
//	if(PID_Flag == 1)
//	{
//		 // 获取编码器采集的实际速度
//		ActualA = Speed[0];
//		ActualB = Speed[1];
//		
//		 // 保存上一次的误差(给微分用)
//		ErrorA1 = ErrorA0;
//		ErrorB1 = ErrorB0;
//		
//		 // 计算当前误差 = 目标速度 - 实际速度
//		ErrorA0 = TargetA - ActualA;
//		ErrorB0 = TargetB - ActualB;
//		
//		// 误差积分累加(用来消除静差，让速度更准)
//		ErrorIntA += ErrorA0;
//		ErrorIntB += ErrorB0;
//		
//		// ========== 重要：积分限幅，防止PID失控 ==========
//    if(ErrorIntA >  200) ErrorIntA =  200;
//    if(ErrorIntA < -200) ErrorIntA = -200;
//    if(ErrorIntB >  200) ErrorIntB =  200;
//    if(ErrorIntB < -200) ErrorIntB = -200;
//		
//		//增量式PID公式，计算最终输出
//		OutA = Kp*ErrorA0 + Ki*ErrorIntA + Kd*(ErrorA0 - ErrorA1);
//		OutB = Kp*ErrorB0 + Ki*ErrorIntB + Kd*(ErrorB0 - ErrorB1);
//		
//		if(OutA >  99)OutA = 99;
//		if(OutA < -99)OutA =-99;

//		if(OutB >  99)OutB = 99;
//		if(OutB < -99)OutB =-99;
//		
//		CAR_GO(OutA,OutB);

//		 PID_Flag = 0;
//	}
//}
//#include "PID.h"


///*==================== PID 变量定义 ====================*/
//float SpeedTargetA, SpeedTargetB, SpeedActualA, SpeedActualB, SpeedOutA, SpeedOutB;	             //目标值，实际值，输出值
//float SpeedAKp = 0.6, SpeedAKi = 0.1, SpeedAKd = 0;					                             //比例系数，积分系数，微分系数
//float SpeedBKp = 0.8, SpeedBKi = 0.1, SpeedBKd = 0;					                             //比例系数，积分系数，微分系数
//float SpeedErrorA0, SpeedErrorA1,SpeedErrorB0, SpeedErrorB1, SpeedErrorIntA, SpeedErrorIntB;		   //本次误差，上次误差，误差积分

///*==================== PID 变量定义 ====================*/
//float LocationTargetA, LocationTargetB, LocationActualA, LocationActualB, LocationOutA, LocationOutB;	             //目标值，实际值，输出值
//float LocationKp = 0.3, LocationKi = 0, LocationKd = 0;					                             //比例系数，积分系数，微分系数
//float LocationErrorA0, LocationErrorA1, LocationErrorB0, LocationErrorB1, LocationErrorIntA, LocationErrorIntB;		   //本次误差，上次误差，误差积分

//uint8_t PID_Speed_Flag = 0;    //速度PID标志位
//uint8_t PID_Location_Flag = 0; //位置PID标志位

//uint16_t Location_GetA,Location_GetB;

// PID初始化(上电执行一次)
//void PID_Init(void)
//{    
//		// 清零状态，防止开机抖动
//    LocationTargetA = 0;                               // 目标位置点
//    LocationTargetB = 0;
//    LocationErrorA0 = LocationErrorA1 = 0;                     // 误差清零
//    LocationErrorB0 = LocationErrorB1 = 0;
//    LocationErrorIntA = LocationErrorIntB = 0;                 // 积分清零
//    LocationOutA = LocationOutB = 0;                           // 输出PWM清零

//    // 清零状态，防止开机抖动
//    SpeedTargetA = 0;                               // 目标速度点
//    SpeedTargetB = 0;
//    SpeedErrorA0 = SpeedErrorA1 = 0;                     // 误差清零
//    SpeedErrorB0 = SpeedErrorB1 = 0;
//    SpeedErrorIntA = SpeedErrorIntB = 0;                 // 积分清零
//    SpeedOutA = SpeedOutB = 0;                           // 输出PWM清零

//}

//void Pid_Display(void)
//{
//	if(PID_Speed_Flag == 1)//PID 速度环计算 ---------------速度闭环
//	{
//		 // 获取滤波后的实际速度
//		SpeedActualA = SpeedA_Filtered;
//		SpeedActualB = SpeedB_Filtered;
//		
//		 // 保存上一次的误差(给微分用)
//		SpeedErrorA1 = SpeedErrorA0;
//		SpeedErrorB1 = SpeedErrorB0;
//		
//		 // 计算当前误差 = 目标速度 - 实际速度
//		SpeedErrorA0 = SpeedTargetA - SpeedActualA;
//		SpeedErrorB0 = SpeedTargetB - SpeedActualB;
//		
//		// 积分处理
//		if(SpeedAKi != 0)
//				SpeedErrorIntA += SpeedErrorA0;
//		else
//				SpeedErrorIntA = 0;
//		
//		if(SpeedBKi != 0)
//				SpeedErrorIntB += SpeedErrorB0;
//		else
//				SpeedErrorIntB = 0;
//			
//		// 误差积分累加
//		SpeedErrorIntA += SpeedErrorA0;
//		SpeedErrorIntB += SpeedErrorB0;
//		
//		// ========== 积分限幅，防止PID失控 ==========
//    if(SpeedErrorIntA >  200) SpeedErrorIntA =  200;
//    if(SpeedErrorIntA < -200) SpeedErrorIntA = -200;
//    if(SpeedErrorIntB >  200) SpeedErrorIntB =  200;
//    if(SpeedErrorIntB < -200) SpeedErrorIntB = -200;
//		
//		//增量式PID公式，计算最终输出(控制PWM)
//		SpeedOutA = SpeedAKp*SpeedErrorA0 + SpeedAKi*SpeedErrorIntA + SpeedAKd*(SpeedErrorA0 - SpeedErrorA1);
//		
//		SpeedOutB = SpeedBKp*SpeedErrorB0 + SpeedBKi*SpeedErrorIntB + SpeedBKd*(SpeedErrorB0 - SpeedErrorB1);
//		
//		if(SpeedOutA >  30)SpeedOutA = 30;
//		if(SpeedOutA < -30)SpeedOutA =-30;

//		if(SpeedOutB >  30)SpeedOutB = 30;
//		if(SpeedOutB < -30)SpeedOutB =-30;
//		
//		CAR_GO(SpeedOutA,SpeedOutB);

//		 PID_Speed_Flag = 0;
//	}
//	
//}