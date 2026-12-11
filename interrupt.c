/*
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "interrupt.h"

static volatile uint8_t button_event = 0;

void Interrup_Init()
{
	//PD2 as Input
	DDRD &= ~(1 << PD2);
	
	// Enable internal pull -up
	PORTD |= (1 << PD2);
	
	//configure INT0 for Falling edge
	MCUCR &= ~(1 << ISC00);
	MCUCR |= (1 << ISC01);
	
	// Clear pending interrupt flag
	GIFR |= ( 1 << INTF0);
	
	// enable INT0
	GICR |= (1 << INT0);
	
	//enable global interrupt
	sei();
}


ISR(INT0_vect)
{
	// Disable INT0 untill button is processed
	GICR &= ~(1 << INT0);
	
	// NOTify main loop
	button_event = 1;
}


uint8_t Interrupt_GetButtonEvent()
{
	if(button_event)
	{
		button_event =0;
		return 1;
	}
	return 0;
}


void Interrupt_RearmButton()
{
	// Clear pending interrupt flag
	GIFR |= (1<<INTF0);
	
	// enable INT0 
	GICR |= (1 << INT0);
}
*/