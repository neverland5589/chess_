#include "stm32f10x.h"                  // Device header


uint8_t Key_Num;//全局变量用于存储键码值

void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB|RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitTypeStructure;
	GPIO_InitTypeStructure.GPIO_Mode=GPIO_Mode_IPU;//上拉输入，假设是另一端接低电平
	GPIO_InitTypeStructure.GPIO_Pin=GPIO_Pin_5|GPIO_Pin_9|GPIO_Pin_13;
	GPIO_InitTypeStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitTypeStructure);
	GPIO_InitTypeStructure.GPIO_Pin = GPIO_Pin_4;
	GPIO_Init(GPIOA,&GPIO_InitTypeStructure);
}

uint8_t Key_GetNum(void)
{
	uint8_t Temp;
	if(Key_Num)
	{
		Temp=Key_Num;
		Key_Num=0;//等待下次被按下
		return Temp;
	}
	return 0;
}

uint8_t Key_GetState(void)
{
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_5)==0)
	{
	return 1;
	}
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_13)==0)
	{
	return 2;
	}
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4)==0)
	{
	return 3;
	}
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_9)==0)
	{
	return 4;
	}

    return 0;
}
void Key_Tick(void)
{
	static uint8_t Count;
	static uint8_t CurrState,PrevState;

	Count ++;
	
	if(Count>=10)
	{
		Count=0;
		
		PrevState=CurrState;     //保存前次状态
		CurrState=Key_GetState();//读取当前状态
		
		if(CurrState==0&&PrevState!=0)//检测上升沿：当前为0（松手状态）
			                          //前次不为0（即按下）
		{
			Key_Num=PrevState;//保存前次按下的键码值
		}
	}
}