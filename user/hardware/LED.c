#include "stm32f10x.h"                  // Device header

/**
  * @brief  LED初始化函数
  * @param  无
  * @retval 无
  * @note   初始化GPIOA的Pin1和Pin2为推挽输出模式，初始状态为高电平（LED熄灭）
  */
void LED_Init(void)
{
	// 使能GPIOA的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	
	// 定义GPIO初始化结构体变量
	GPIO_InitTypeDef GPIO_Initsructure;
	GPIO_Initsructure.GPIO_Mode = GPIO_Mode_Out_PP; // 配置GPIO模式为推挽输出
	GPIO_Initsructure.GPIO_Speed = GPIO_Speed_50MHz;// 配置GPIO输出速度为50MHz
	GPIO_Initsructure.GPIO_Pin = GPIO_Pin_13;
	GPIO_Init(GPIOC,&GPIO_Initsructure);
	GPIO_SetBits(GPIOC,GPIO_Pin_13);//高电平灭，初始灭
}
//将GPIOA的Pin1置为低电平，点亮LED1
void LED_ON(void)
{
	GPIO_ResetBits(GPIOC,GPIO_Pin_13);
}

//将GPIOA的Pin1置为低电平，点亮LED1
void LED_OFF(void)
{
	GPIO_SetBits(GPIOC,GPIO_Pin_13);
}

/**
  * @brief  翻转LED1状态
  * @param  无
  * @retval 无
  * @note   读取LED1当前状态，如果点亮则熄灭，如果熄灭则点亮
  */
void LED_Turn(void)
{
	if(GPIO_ReadOutputDataBit(GPIOC,GPIO_Pin_13)==0)
	{
			GPIO_SetBits(GPIOC,GPIO_Pin_13);
	}
	else 
	{
			GPIO_ResetBits(GPIOC,GPIO_Pin_13);
	}
}