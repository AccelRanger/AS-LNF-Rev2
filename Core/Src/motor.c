#include "motor.h"
#include "main.h"   /* pulls in the right stm32xxxx_hal.h for your chip */

#define MOTOR_ARR  999U  /* 1000 PWM steps */

static TIM_HandleTypeDef htim_motor;

/* Timer kernel clock for TIM1 (on APB2): equals PCLK2 if the APB2 prescaler
 * is 1, otherwise 2 x PCLK2. This holds for H7 (TIMPRE=0) and F4/F7. */
static uint32_t tim1_clock_hz(void)
{
    uint32_t hclk  = HAL_RCC_GetHCLKFreq();
    uint32_t pclk2 = HAL_RCC_GetPCLK2Freq();
    return (pclk2 == hclk) ? hclk : 2U * pclk2;
}

void Motor_Init(void)
{
    GPIO_InitTypeDef g = {0};
    TIM_OC_InitTypeDef oc = {0};

    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_TIM1_CLK_ENABLE();

    /* PE9, PE11, PE13, PE14 -> TIM1_CH1..CH4 (AF1) */
    g.Pin       = GPIO_PIN_9 | GPIO_PIN_11 | GPIO_PIN_13 | GPIO_PIN_14;
    g.Mode      = GPIO_MODE_AF_PP;
    g.Pull      = GPIO_PULLDOWN;          /* keep the driver inputs LOW during reset */
    g.Speed     = GPIO_SPEED_FREQ_LOW;
    g.Alternate = GPIO_AF1_TIM1;
    HAL_GPIO_Init(GPIOE, &g);

    uint32_t psc = tim1_clock_hz() / (MOTOR_PWM_HZ * (MOTOR_ARR + 1U));
    if (psc > 0U) psc -= 1U;

    htim_motor.Instance               = TIM1;
    htim_motor.Init.Prescaler         = psc;
    htim_motor.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim_motor.Init.Period            = MOTOR_ARR;
    htim_motor.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim_motor.Init.RepetitionCounter = 0;
    htim_motor.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    HAL_TIM_PWM_Init(&htim_motor);

    oc.OCMode       = TIM_OCMODE_PWM1;
    oc.Pulse        = 0;                  /* start with all inputs LOW = coast */
    oc.OCPolarity   = TIM_OCPOLARITY_HIGH;
    oc.OCNPolarity  = TIM_OCNPOLARITY_HIGH;
    oc.OCFastMode   = TIM_OCFAST_DISABLE;
    oc.OCIdleState  = TIM_OCIDLESTATE_RESET;
    oc.OCNIdleState = TIM_OCNIDLESTATE_RESET;
    HAL_TIM_PWM_ConfigChannel(&htim_motor, &oc, TIM_CHANNEL_1);
    HAL_TIM_PWM_ConfigChannel(&htim_motor, &oc, TIM_CHANNEL_2);
    HAL_TIM_PWM_ConfigChannel(&htim_motor, &oc, TIM_CHANNEL_3);
    HAL_TIM_PWM_ConfigChannel(&htim_motor, &oc, TIM_CHANNEL_4);

    /* TIM1 is an advanced timer: HAL_TIM_PWM_Start also sets MOE (main output enable). */
    HAL_TIM_PWM_Start(&htim_motor, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim_motor, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim_motor, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim_motor, TIM_CHANNEL_4);
}

/* Set one DRV8833 channel pair. In PWM1 mode, CCR = ARR+1 means 100% HIGH. */
static void set_bridge(uint32_t ch_in1, uint32_t ch_in2, int32_t speed)
{
    const uint32_t full = MOTOR_ARR + 1U;

    if (speed >  MOTOR_MAX) speed =  MOTOR_MAX;
    if (speed < -MOTOR_MAX) speed = -MOTOR_MAX;

    uint32_t mag = (uint32_t)(speed < 0 ? -speed : speed);
    uint32_t d   = mag * full / MOTOR_MAX;
    uint32_t in1, in2;

#if MOTOR_SLOW_DECAY
    /* One input held HIGH, the other PWMed: drive when LOW, brake when HIGH. */
    if (speed >= 0) { in1 = full;     in2 = full - d; }
    else            { in1 = full - d; in2 = full;     }
#else
    /* One input PWMed, the other LOW: drive when HIGH, coast when LOW. */
    if (speed >= 0) { in1 = d; in2 = 0; }
    else            { in1 = 0; in2 = d; }
#endif

    __HAL_TIM_SET_COMPARE(&htim_motor, ch_in1, in1);
    __HAL_TIM_SET_COMPARE(&htim_motor, ch_in2, in2);
}

void Motor_Set(int16_t left, int16_t right)
{
#if MOTOR_LEFT_INVERT
    left = -left;
#endif
#if MOTOR_RIGHT_INVERT
    right = -right;
#endif
    set_bridge(TIM_CHANNEL_1, TIM_CHANNEL_2, left);
    set_bridge(TIM_CHANNEL_3, TIM_CHANNEL_4, right);
}

void Motor_Stop(void)
{
    Motor_Set(0, 0);
}
