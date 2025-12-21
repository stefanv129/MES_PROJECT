/*
 * stepper.h
 *
 *  Created on: Dec 15, 2025
 *      Author: voine
 */

#ifndef STEPPER_H_
#define STEPPER_H_

#define OPENING_DIR	(0U)
#define CLOSING_DIR	(1U)
#define MICRO_STEP_COUNT	(1U)	//1/1 BY DEFAULT

#include <stdint.h>

uint32_t degrees_to_steps(uint32_t degrees);
void Stepper_Move(uint32_t steps, uint8_t direction);

#endif /* STEPPER_H_ */
