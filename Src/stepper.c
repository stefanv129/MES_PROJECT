/*
 * stepper.c
 *
 *  Created on: Dec 15, 2025
 *      Author: voine
 */


#include "stepper.h"
#include "timer.h"
#include "gpio.h"



uint32_t degrees_to_steps(uint32_t degrees) {
    // 1.8 degree motor (200 steps) at 1/16 microstepping
	// use macro maybe
    return (degrees * 200 * MICRO_STEP_COUNT) / 360;
}


void Stepper_Move(uint32_t steps, uint8_t direction)
{

    if (direction) {
        GPIO_Write_Pin(GPIOA, GPIO_PIN_5,GPIO_STATE_ENABLE);
    } else {
    	GPIO_Write_Pin(GPIOA, GPIO_PIN_5,GPIO_STATE_DISABLE);
    }

    TIM3->CNT = 0;

    GP_TIM_Start_PWM(TIM3, TIM_CHANNEL_1);

    GPIO_Write_Pin(GPIOA, GPIO_PIN_6, GPIO_STATE_DISABLE);
    //OR GND THE ENABLE PIN

    AD_TIM_Start_Timer(TIM1, steps);//will need a stepts to time fucntion..
    //pwm is 1 khz so its right

    //BOTH TIMERRS TICK AT 1KHZ
}
