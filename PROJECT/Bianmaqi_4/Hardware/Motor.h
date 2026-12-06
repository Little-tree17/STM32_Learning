#ifndef __MOTOR_H
#define __MOTOR_H
#include "stm32f10x.h"

void Motor_Init(void);
void Motor_SetLeftSpeed(int16_t speed);
void Motor_SetRightSpeed(int16_t speed);

#endif
