#include "timer.h"
#include "stm32f10x.h"
void TIMER_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_Init_structure;

    //开启定时器
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);

    //时基配置
    TIM_TimeBaseStructure.TIM_Prescaler = 7200 - 1;
    TIM_TimeBaseStructure.TIM_Period = 10 - 1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);

    //清理中断标志位
    TIM_ClearFlag(TIM4,TIM_FLAG_Update);

    //开启定时器更新中断
    TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);

    NVIC_Init_structure.NVIC_IRQChannel = TIM4_IRQn;
    NVIC_Init_structure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init_structure.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init_structure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_Init(&NVIC_Init_structure);

    //启动定时器
    TIM_Cmd(TIM4,ENABLE);
}    