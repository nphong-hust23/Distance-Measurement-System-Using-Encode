
#ifndef INC_TIMER_H_
#define INC_TIMER_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>


#define ENCODER_PPR        600.0f
#define ENCODER_X          4.0f
#define ENCODER_CIRC_MM    240.0f



void Encoder_Init(TIM_HandleTypeDef *htim);

int32_t Encoder_GetCount(TIM_HandleTypeDef *htim);

float Encoder_GetPosition_mm(TIM_HandleTypeDef*htim);

void Encoder_Reset(TIM_HandleTypeDef *htim);


#endif
