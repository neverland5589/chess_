#include "stm32f10x.h"
#include "step.h"
#include "PWM.h"

#define M1_DIR_PORT     GPIOA
#define M1_DIR_PIN      GPIO_Pin_5

#define M1_PUL_PORT     GPIOA
#define M1_PUL_PIN      GPIO_Pin_6 

#define M2_DIR_PORT     GPIOB
#define M2_DIR_PIN      GPIO_Pin_14

#define M2_PUL_PORT     GPIOA
#define M2_PUL_PIN      GPIO_Pin_7
volatile uint32_t Step1_Count;
volatile uint32_t Step2_Count;
void step_init()
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitTypeStructure;
	GPIO_InitTypeStructure.GPIO_Mode=GPIO_Mode_Out_PP;//推挽输出，用于输出DIR方向信号和PUL脉冲信号
	GPIO_InitTypeStructure.GPIO_Pin=GPIO_Pin_5;
	GPIO_InitTypeStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitTypeStructure);
	GPIO_InitTypeStructure.GPIO_Pin=GPIO_Pin_14;
	GPIO_Init(GPIOB,&GPIO_InitTypeStructure);

    PWM_Init();
}
/*
motor           选择x轴还是y轴电机，1-2
dir             方向：1--正传 0--反转
step            脉冲个数；实际转动角度与电机步距角和驱动器细分有关
当作用motor1时,方向给正时朝X轴正半轴运动，反之负半轴运动
当作用motor2时,方向给正时朝Y轴正半轴运动，反之负半轴运动
*/
void Step_Run(uint8_t motor, uint8_t dir, uint32_t step)
{
    if (step == 0)
    {
        if (motor == STEP_MOTOR_1)
        {
            PWM_SetCompare1(0);
            Step1_Count = 0;
        }
        else if (motor == STEP_MOTOR_2)
        {
            PWM_SetCompare2(0);
            Step2_Count = 0;
        }
        return;
    }

    if (motor == STEP_MOTOR_1)//X轴
    {
        //方向
        if (dir)
            GPIO_SetBits(M1_DIR_PORT, M1_DIR_PIN);
        else
            GPIO_ResetBits(M1_DIR_PORT, M1_DIR_PIN);

        Step1_Count = step;
        PWM_SetCompare1(100);//100/200给一半占空比
    }

    else if (motor == STEP_MOTOR_2)
    {
        if (dir)
            GPIO_ResetBits(M2_DIR_PORT, M2_DIR_PIN);
        else
            GPIO_SetBits(M2_DIR_PORT, M2_DIR_PIN);
        Step2_Count = step;
        PWM_SetCompare2(100);  
    }
}

//步进电机专用定时器
void TIM3_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) == SET)
    {
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update);

        if (Step1_Count > 0)
        {
            Step1_Count--;

            if (Step1_Count == 0)
            {
                PWM_SetCompare1(0);   // 电机1停止
            }
        }

        if (Step2_Count > 0)
        {
            Step2_Count--;

            if (Step2_Count == 0)
            {
                PWM_SetCompare2(0);   // 电机2停止
            }
        }
    }
}
