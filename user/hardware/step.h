#ifndef __step_H
#define __step_H

#define STEP_MOTOR_1    1//电机编号
#define STEP_MOTOR_2    2

#define STEP_DIR_CW     1
#define STEP_DIR_CCW    0

extern volatile uint32_t Step1_Count;
extern volatile uint32_t Step2_Count;
void step_init();

void Step_Run(uint8_t motor, uint8_t dir, uint32_t step);

#endif
