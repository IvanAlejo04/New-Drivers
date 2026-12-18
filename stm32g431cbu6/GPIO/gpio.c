/*
 * gpio.c
 *
 *  Created on: Dec 12, 2026
 *      Author: Ivan
 */

#include "gpio.h"

/* GPIO clock init function */

static inline int safety(GPIO_TypeDef *GPIO, uint8_t PIN)
{
	if ((uintptr_t) GPIO < (uintptr_t) GPIOA
			|| (uintptr_t) GPIO > (uintptr_t) GPIOG) {
		return 1;
	}

	if (PIN > 15) {
		return 1;
	}
	return 0;
}

int gpio_clk_init(GPIO_TypeDef *g)
{
	/* enable peripheral clock for GPIO (for us to be able to configure it) */

	if (g == GPIOA) {
		RCC->AHB2ENR |= (1U << 0);
		return 0;
	} else if (g == GPIOB) {
		RCC->AHB2ENR |= (1U << 1);
		return 0;
	} else if (g == GPIOC) {
		RCC->AHB2ENR |= (1U << 2);
		return 0;
	} else if (g == GPIOD) {
		RCC->AHB2ENR |= (1U << 3);
		return 0;
	} else if (g == GPIOE) {
		RCC->AHB2ENR |= (1U << 4);
		return 0;
	} else if (g == GPIOF) {
		RCC->AHB2ENR |= (1U << 5);
		return 0;
	} else if (g == GPIOG) {
		RCC->AHB2ENR |= (1U << 6);
		return 0;
	} else {
		return 1;
	}

}

/* GPIO pin init funtion */

int gpio_pin_init(GPIO_TypeDef *GPIO, uint8_t PIN, GPIO_Mode M)
{

	/* enable modes output, input, alternate function
	 00: Input mode
	 01: General purpose output mode
	 10: Alternate function mode
	 11: Analog mode (reset state)
	 */

	/* safety checks */
	if (safety(GPIO, PIN)) {
		return 1;
	}
	if (M > 0b11) {
		return 1;
	}

	GPIO->MODER &= ~(0x3U << ((uint32_t) PIN * 2));
	GPIO->MODER |= ((uint32_t) M << ((uint32_t) PIN * 2));

	return 0;
}

/* write function */

int gpio_pin_write(GPIO_TypeDef *GPIO, uint8_t PIN, GPIO_Pin_State STATE)
{
	/* safety net */
	if (safety(GPIO, PIN)) {
		return 1;
	}

	/* put value on BSRR */

	/* if high then just put the state on the BSRR */
	if (STATE == HIGH) {
		GPIO->BSRR = (1U << (uint32_t) PIN);
		return 0;
	}
	/* if low then add 16 to the pin spot as per data sheet */
	if (STATE == LOW) {
		GPIO->BSRR = (1U << ((uint32_t) PIN + 16));
		return 0;
	} else {
		return 1;
	}
}

/* toggle function */

int gpio_pin_toggle(GPIO_TypeDef *GPIO, uint8_t PIN)
{

	/* safety net */
	if (safety(GPIO, PIN)) {
		return 1;
	}

	/* read the pin state and toggle it*/
	uint32_t state;
	state = (GPIO->ODR) >> (uint32_t) PIN;
	state = state & (uint32_t) 0x1;

	if (state) {
		GPIO->BSRR = (1U << ((uint32_t) PIN + 16));
		return 0;
	} else {
		GPIO->BSRR = (1U << (uint32_t) PIN);
		return 0;
	}
}
