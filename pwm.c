
#include <avr/io.h>
#include <stdint.h>

#include "pwm.h"


void PWM_Init()
{
	//set PB3 (OC0) as output
	
	DDRB |= (1 << PB3);
	
	// Initial duty cycle = 0
	OCR0 = 0;
	
	// configoure Timer0
	// fastpwwm
	// non inverting mode  // perscale = 64
	
	TCCR0 = (1 << WGM00) | ( 1 << WGM01)  | (1 << COM01) | ( 1 << CS01) | ( 1 << CS00);
	
	
}

void PWM_SetDuty(uint8_t duty)
{
	// Limit duty cycle to 100
	if(duty > 100)
	{
		duty = 100;
	}
	
	// Exact 0% duty
	if(duty == 0)
	{
		TCCR0 &= ~((1<<COM01) | (1 << COM00));
		PORTB &= ~(1 << PB3);
		OCR0 = 0;
		return;
	}
	
	// Enable Non-Inverting PWM
	TCCR0 &= ~((1 << COM01) | (1 << COM00));
	TCCR0 |= (1 << COM01);
	
	//convert percentage to 8 bit ocr0 value
	OCR0 = ((uint16_t)duty * 255) / 100;
	
	
}