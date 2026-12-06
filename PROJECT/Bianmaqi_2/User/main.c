#include "stm32f10x.h"
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "Encoder.h"
#include "Motor.h"

int16_t Speed;
int32_t Total_Pulse = 0; 
// 1. 你需要算出一个90度对应的脉冲数（假设算出来是 189）
int32_t Target_Angle_Pulse = 250; 

int main(void)
{
    OLED_Init();
    Timer_Init();
    Encoder_Init();
    Motor_Init();
    
    OLED_ShowString(1, 1, "Turning:");

    
    // 2. 启动原地打转（左轮正转，右轮反转）
    // 注意：速度不要给太大，否则由于惯性，转完90度会多滑出去很多
    Motor_SetLeftSpeed(200);   // 左轮前进
    Motor_SetRightSpeed(-200); // 右轮后退
    
    while (1)
    {
        // 屏幕上实时显示已经转了多少脉冲
        OLED_ShowSignedNum(2, 7, Total_Pulse, 8);
        
        // 3. 核心逻辑：判断是否达到了目标角度
        // 💡 思考：因为原地转圈时，轮子一直在转，Total_Pulse 会不会一直累加？
        // 如果是累加，你只要判断 Total_Pulse >= Target_Angle_Pulse 即可。
        if (Total_Pulse >= Target_Angle_Pulse) 
        {
            // 4. 刹车！
            Motor_SetLeftSpeed(0); 
            Motor_SetRightSpeed(0); 
            
            // 5. 死循环防溜车
            while(1) 
            {
                // 可以在这里亮个灯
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
      	
		if (Speed<0)
		{
			Speed = -Speed;
		}
		
		Total_Pulse += Speed;	
		
		TIM2->SR = ~0x0001; 
    }
}
