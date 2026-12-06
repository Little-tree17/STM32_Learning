#include "stm32f10x.h"
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "Encoder.h"
#include "Motor.h"
#include "Key.h"


//定义变量，在主程序外面
int16_t Speed;
int32_t Total_Pulse = 0; 
int32_t Target_Pulse = 2751; // ⚠️ 这里换成量出来的目标距离对应的脉冲数！一米
int32_t Target_Angle_Pulse = 250; // 1. 你需要算出一个90度对应的脉冲数



int main(void)
{
	//...初始化代码...
	OLED_Init();
	Timer_Init();
	Encoder_Init();
	Motor_Init();
	
	OLED_ShowString(1, 1, "Turning:");
	OLED_ShowString(2, 1, "Turning:");
	
	
	OLED_ShowString(1, 1, "Go, 1m");
	Total_Pulse = 0;                                 //清零重计
	Motor_SetLeftSpeed(200);
	Motor_SetRightSpeed(200);
	while(Total_Pulse < 2715);                       //死等，直到走完一米
	Motor_SetLeftSpeed(0);Motor_SetRightSpeed(0);    //刹车
	Delay_ms(500);                                   //停半秒缓一缓
    
	
	OLED_ShowString(1, 1, "Turn 90");
	Total_Pulse = 0;
	Motor_SetLeftSpeed(200);
	Motor_SetRightSpeed(-200);
	while(Total_Pulse < Target_Angle_Pulse);//死等，直到转完九十度
	Motor_SetLeftSpeed(0);Motor_SetRightSpeed(0);//刹车
	Delay_ms(500);
	
	OLED_ShowString(1, 1, "Go 1m Again");
	Total_Pulse = 0;
	Motor_SetLeftSpeed(200);
	Motor_SetRightSpeed(200);
	while(Total_Pulse < 2751);//死等，再走一米，直到一米走完
	Motor_SetLeftSpeed(0);Motor_SetRightSpeed(0);//刹车
	
	while(1);
		
}

// 中断函数保持不变
void TIM2_IRQHandler(void)
{
    if (TIM2->SR & 0x0001) 
    {
        Speed = Encoder_Get();
      	
		if (Speed<0)//给反转的轮子速度取一个绝对值，否则，一正一负，相互抵消，那OLED上显示的数字就一直卡在0
		{
			Speed = -Speed;//如果speed<0,那speed = -speed,取反后，再等于speed
		}
		
		Total_Pulse += Speed;	//进行累加，被检测轮子的正、反转都进行累加，累加在一起为轮子当前的速度
		
		TIM2->SR = ~0x0001; 
    }
}
