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
uint8_t State = 0;//状态机变量，0表示待机，1表示“正在转弯”


int main(void)
{
    // ... 初始化代码 ...
    OLED_Init();
    Timer_Init();
    Encoder_Init();
    Motor_Init();
	Key_Init();
	
	OLED_ShowString(1, 1, "State: Wait");
	OLED_ShowString(2, 1, "Dis:");
	
    while(1)
	{
		OLED_ShowSignedNum(2, 5, Total_Pulse, 8);
		
		//1.如果当前状态在“待机”状态(State == 0)
		
		if(State == 0)
		{
			uint8_t KeyNum = Key_GetNum();//查询按键的状态是还是1，将KeyNum中读取到的数据赋值到Key_GetNum（）这个变量中；
			
			
			if(KeyNum == 1)
			{
				Total_Pulse = 0;//脉冲清零
				Motor_SetLeftSpeed(200);
				Motor_SetRightSpeed(-200);//开始转弯
			
				State = 1;//核心，把状态切换为“正在转弯”
				OLED_ShowString(1, 1, "State: Turn");
			}			
		
		}
	
		//2.如果当前在“转弯”状态(State == 1)
		else if(State == 1)
		{
			if(Total_Pulse >= Target_Angle_Pulse)
			{
				Motor_SetLeftSpeed(0);
				Motor_SetRightSpeed(0);//刹车
				
				State = 2;//把状态切换为：已结束
				OLED_ShowString(1, 1, "State: Done");
			}
		}
		
		//3.如果当前在“已结束状态”(Stste == 2)
		else if(State == 2)
		{
			
			Delay_ms(100);
			
			
			if(Key_GetNum() == 1)
			{
				State = 0;
				OLED_ShowString(1, 1, "State: Wait");
			}
		}
	}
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
