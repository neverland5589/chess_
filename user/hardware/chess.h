#ifndef __chess_H
#define __chess_H

void Chess_Init();
void chess_up();
void chess_down();
void Chess_MoveDeltaXY_Step(int64_t x_step,int64_t y_step);
void Chess_MoveDeltaXY_MM(float x_mm,float y_mm);

#endif