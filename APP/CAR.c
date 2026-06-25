#include "CAR.h"

void CAR_GO(int L,int R)
{
	if(R>=0)
	{
		BIN1_OFF();
		BIN2_ON();
		TIM2->CCR2 = R;
	}
	else if(R<0)
	{
		BIN1_ON();
		BIN2_OFF();
		TIM2->CCR2 = -R;
	}
	
	if(L>=0)
	{
		AIN1_OFF();
		AIN2_ON();
		TIM2->CCR1 = L;
	}
	else if(L<0)
	{
		AIN1_ON();
		AIN2_OFF();
		TIM2->CCR1 = -L;
	}
	
}
