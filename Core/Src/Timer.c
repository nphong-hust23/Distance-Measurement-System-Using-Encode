
#include "Timer.h"



void Encoder_Init(TIM_HandleTypeDef *htim)
{
    HAL_TIM_Encoder_Start(htim, TIM_CHANNEL_ALL);
}

int32_t Encoder_GetCount(TIM_HandleTypeDef *htim){
    return (int32_t)__HAL_TIM_GET_COUNTER(htim);
}



float Encoder_GetPosition_mm(TIM_HandleTypeDef *htim)
{
    int32_t count = Encoder_GetCount(htim);

    float mm = (float)count / (ENCODER_PPR * ENCODER_X) * ENCODER_CIRC_MM;

    return mm;
}

void Encoder_Reset(TIM_HandleTypeDef *htim)
{
    __HAL_TIM_SET_COUNTER(htim, 0);
}




