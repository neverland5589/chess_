#include "stm32f10x.h"
#include "Servo.h"

#define SERVO_PORT   GPIOB
#define SERVO_PIN    GPIO_Pin_0

void Servo_Init()
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = SERVO_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(SERVO_PORT,&GPIO_InitStructure);

    GPIO_ResetBits(SERVO_PORT, SERVO_PIN);//高电平为有效脉冲，初始为0

    //初始化TIM2
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);

    TIM_InternalClockConfig(TIM2);

    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
                     
    TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;
    TIM_TimeBaseStructure.TIM_Period = 20000 - 1;//20mS
    TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);//初始化


    /*cc1比较值
    1500 us= 1.5ms -- 90°
    */

    TIM_SetCompare1(TIM2,1500);
    TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);//开启更新中断
    TIM_ClearITPendingBit(TIM2, TIM_IT_CC1);
    TIM_ITConfig(TIM2, TIM_IT_CC1, ENABLE);//开启比较中断
    //配置定时器2中断
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    TIM_Cmd(TIM2,ENABLE);
}

/*
设置舵机角度 angle∈0-180°
*/
void Servo_SetAngle(uint8_t angle)
{
    uint16_t pulse_us;
    if(angle>180)    angle = 180;

    pulse_us = 500 + (uint16_t)angle*2000/180;

    if(pulse_us>2500)pulse_us = 2500;
    if(pulse_us<500)   pulse_us = 500;
    
    TIM_SetCompare1(TIM2, pulse_us);
}

void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
    {
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
        // 每20ms开始，PB0拉高
        GPIO_SetBits(GPIOB, GPIO_Pin_0);
    }

    if (TIM_GetITStatus(TIM2, TIM_IT_CC1) == SET)
    {
        TIM_ClearITPendingBit(TIM2, TIM_IT_CC1);
        //到达舵机脉宽时间，PB0拉低
        GPIO_ResetBits(GPIOB, GPIO_Pin_0);
    }
}