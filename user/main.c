#include "stm32f10x.h"
#include "LED.h"
#include "KEY.H"
#include "OLED.H"
#include "system/timer/timer.h"
#include "Delay.h"
#include "electromagnet.h"
#include "chess.h"
#include "step.h"
volatile uint32_t count = 0;//调试变量

int main(void)
{
    TIMER_Init();
    LED_Init();
    OLED_Init();
    Key_Init(); 
    Chess_Init();

    Chess_MoveDeltaXY_MM(10,0);
    // unsigned char key;
    while(1)
    {
        // key = Key_GetNum();  
    }
}

void TIM4_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM4,TIM_IT_Update) == SET)
    {
        TIM_ClearITPendingBit(TIM4,TIM_IT_Update);
        Key_Tick();
    }
}
