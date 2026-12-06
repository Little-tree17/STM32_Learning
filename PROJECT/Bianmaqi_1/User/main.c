#include "stm32f10x.h"
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "Encoder.h"
#include "Motor.h"

int16_t Speed;
int32_t Total_Pulse = 0;
int32_t Target_Pulse = 3302; // ⚠️ 这里换成量出来的目标距离对应的脉冲数！

int main(void)
{
    OLED_Init();
    Timer_Init();
    Encoder_Init();
    Motor_Init();
    
    OLED_ShowString(1, 1, "Spd:");
    OLED_ShowString(2, 1, "Dis:");
    
    // 启动电机
    Motor_SetLeftSpeed(300); 
    Motor_SetRightSpeed(300);
    
    while (1)
    {
        OLED_ShowSignedNum(1, 5, Speed, 5);
        OLED_ShowSignedNum(2, 5, Total_Pulse, 8);
        
        // 🎯 核心逻辑：达到目标脉冲，立刻刹车
        if (Total_Pulse >= Target_Pulse) 
        {
            Motor_SetLeftSpeed(0); // 左轮停
            Motor_SetRightSpeed(0); // 右轮停
            
            // 刹车后进入死循环，不再执行任何动作，防止继续溜车
            while(1) 
            {
                // 可以在这里闪烁 OLED 或者亮个灯，表示“已到达”
            }
        }
    }
}

void TIM2_IRQHandler(void)
{
	// 直接判断 TIM2 状态寄存器的第 0 位（底层寄存器操作）
	if (TIM2->SR & 0x0001) 
	{
		Speed = Encoder_Get();
		Total_Pulse += Speed;
		
		// 手动清除标志位
		TIM2->SR = ~0x0001; 
	}
}

