#include "stm32f10x.h"
#include "electromagnet.h"


#define ELECTRO_PORT GPIOA
#define ELECTRO_PIN  GPIO_Pin_8
void Electro_Init()
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//开启gpioa

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = ELECTRO_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(ELECTRO_PORT,&GPIO_InitStructure);

    GPIO_ResetBits(ELECTRO_PORT,ELECTRO_PIN);//初始关闭电磁铁
}

void Electro_On()
{
    GPIO_SetBits(ELECTRO_PORT,ELECTRO_PIN);
}
void Electro_Off()
{
    GPIO_ResetBits(ELECTRO_PORT,ELECTRO_PIN);
}
