#include "stm32f10x.h"                  // Device header
#include "PWM.h"

void PWM_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
//	
//	//
//	GPIO_PinRemapConfig(GPIO_PartialRemap1_TIM2,ENABLE);//端口映射
//	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);//可使15
	//配置TIM2pwm输出端口PA0
	GPIO_InitTypeDef GPIO_InitTypeStructure;
	GPIO_InitTypeStructure.GPIO_Mode=GPIO_Mode_AF_PP;//复用推挽输出
	GPIO_InitTypeStructure.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7;
	GPIO_InitTypeStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitTypeStructure);
	
	//配置定时器	
	TIM_InternalClockConfig(TIM3);
	
	TIM_TimeBaseInitTypeDef TIM_TypeStructure;
	TIM_TypeStructure.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TypeStructure.TIM_CounterMode=TIM_CounterMode_Up;

	TIM_TypeStructure.TIM_Period=200-1;//T200
	TIM_TypeStructure.TIM_Prescaler=72-1;//PSC720
	TIM_TypeStructure.TIM_RepetitionCounter=0;

	TIM_TimeBaseInit(TIM3,&TIM_TypeStructure);
	
	//配置PWM	
	TIM_OCInitTypeDef TIM_OCInitTypeStucture;
	TIM_OCStructInit(&TIM_OCInitTypeStucture);//用高级定时器时先赋初始值，防止出错
	TIM_OCInitTypeStucture.TIM_OCMode=TIM_OCMode_PWM1;//
	TIM_OCInitTypeStucture.TIM_OCPolarity=TIM_OCPolarity_High;//有效电平为高电平
	TIM_OCInitTypeStucture.TIM_OutputState=TIM_OutputState_Enable;//输出使能
	TIM_OCInitTypeStucture.TIM_Pulse=0;  //CCR
	TIM_OC1Init(TIM3,&TIM_OCInitTypeStucture);
	TIM_OC2Init(TIM3,&TIM_OCInitTypeStucture);

	TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);
	TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(TIM3, ENABLE);	

	TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
	TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);//定时器中断

	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	
	TIM_Cmd(TIM3,ENABLE);//启动定时器
}	
void PWM_SetCompare1(uint16_t compare)
{
	TIM_SetCompare1(TIM3,compare);//可更改CCR的值
}
void PWM_SetCompare2(uint16_t compare)
{
	TIM_SetCompare2(TIM3,compare);//可更改CCR的值
}