#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

/* ---- Config ------------------------------------------------------------ */
#define MOTOR_PWM_HZ       20000U  /* 20 kHz: you can't hear it, and the DRV8833 handles it fine */
#define MOTOR_MAX          1000    /* speed range is -1000 .. +1000            */
#define MOTOR_SLOW_DECAY   1       /* 1 = slow decay (brake), 0 = fast decay   */
#define MOTOR_LEFT_INVERT  0       /* set to 1 if this motor spins the wrong way */
#define MOTOR_RIGHT_INVERT 0

/* Left:  IN1 = PE9  (TIM1_CH1), IN2 = PE11 (TIM1_CH2)
 * Right: IN1 = PE13 (TIM1_CH3), IN2 = PE14 (TIM1_CH4) */

void Motor_Init(void);
void Motor_Set(int16_t left, int16_t right);   /* -1000 .. +1000 */
void Motor_Stop(void);                         /* brake (slow decay) or coast (fast decay) */

#endif
