/*
 * gpio.h
 *
 *  Created on: Dec 12, 2026
 *      Author: Ivan
 */

#ifndef INC_GPIO_H_
#define INC_GPIO_H_

#include "stm32g431xx.h"

/* ENUM for GPIO mode as per stm32g431cbu6 reference manual
 00: Input mode
 01: General purpose output mode
 10: Alternate function mode
 11: Analog mode (reset state)  
 */
typedef enum {

	INPUT = 0b00U, // input mode
	OUTPUT = 0b01U, // output mode
	AF = 0b10U, // alternate function mode
	ANALOG = 0b11U // analog mode

} GPIO_Mode;

/* ENUM for GPIO pin STATE (ps. I am trying to be explicit here I can just put LOW at first since it is automatic 0 but I am trying to be explicit)*/
typedef enum {
	LOW = 0, HIGH = 1
} GPIO_Pin_State;

#endif /* INC_GPIO_H_ */
