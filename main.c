
#define F_CPU 8000000UL

#include <avr/io.h>
#include "pwm.h"


int main(void)
{
	// Set motor direction
	DDRD |= (1 << PD0) | (1 << PD1);

	PORTD |= (1 << PD0);
	PORTD &= ~(1 << PD1);

	// Initialize PWM
	PWM_Init();

	// Set duty cycle to 50%
	PWM_SetDuty(50);

	while (1)
	{

	}
}
