#include "stm32f10x.h"
#include "chess.h"
#include "electromagnet.h"
#include "Servo.h"
#include "step.h"
#include "Delay.h"
#define STEP_PER_150MM      6400.0f
#define DISTANCE_150MM      15.0f

#define STEP_PER_MM         (STEP_PER_150MM / DISTANCE_150MM)//42.6667步每毫米
#define MM_PER_STEP         (DISTANCE_150MM / STEP_PER_150MM)//0.0234375毫米每步
void Chess_Init()
{
    step_init();
    Servo_Init();
    Electro_Init();
    chess_up();
    Electro_Off();
}

/*控制舵机升z轴*/
void chess_up()
{
    Servo_SetAngle(30);
    // Delay_ms(200);
}

/*降z轴*/
void chess_down()
{
    Servo_SetAngle(110);
    // Delay_ms(200);
}
/*下棋要在*/
// static uint8_t Chess_StepIsStop(void)
// {
//     if (Step1_Count == 0 && Step2_Count == 0)
//         return 1;
//     else
//         return 0;
// }
/*
将步数转换为毫米，方便后续在棋盘上进行坐标映射
输入步数，输出实际走的毫米数
*/
float Chess_StepToMM(int64_t step)
{
    return step * MM_PER_STEP;
}
/*
将毫米转换为步数，方便后续在棋盘上进行坐标映射
输入mm，输出实际需要走的步数     
*/
int Chess_MMToStep(float mm)
{
    return (int)(mm * STEP_PER_MM);
}
/*
移动Δxy，单位step，以后要映射到棋盘上单位是mm
注意step不可传负数，run_step里边是uint类型，传负数系统识别为无穷，停不下来
负步数注意取反再赋值
*/
void Chess_MoveDeltaXY_Step(int64_t x_step,int64_t y_step)
{
    if(x_step>0)Step_Run(1,1,(uint32_t)x_step);//沿x轴正半轴转
    else if(x_step<0)Step_Run(1,0,(uint32_t)-x_step);//沿x轴反向转

    if(y_step>0)Step_Run(2,1,(uint32_t)y_step);//正半轴转
    else if(y_step<0)Step_Run(2,0,(uint32_t)-y_step);    
}
void Chess_MoveDeltaXY_MM(float x_mm,float y_mm)
{
    int x_step = Chess_MMToStep(x_mm);
    int y_step = Chess_MMToStep(y_mm);//将用户端输入的毫米转换为步数
    Chess_MoveDeltaXY_Step(x_step,y_step);//，可正常代入步数移动函数
}
/*
   移动棋子
*/
void Chess_MovePiece(uint32_t from_x,uint32_t from_y,uint32_t to_x,uint32_t to_y)
{
    // int32_t delta_x = to_x - from_x;
    // int32_t delta_y = to_y - from_y;
    // Chess_MoveDeltaXY(delta_x, delta_y);

}
