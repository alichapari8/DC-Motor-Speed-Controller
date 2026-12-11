#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "timer1.h"



static volatile uint8_t sample_ready = 0;

void Timer1_Init(void)
{
	TCCR1A  = 0;
	TCCR1B = (1 << WGM12) | (1 << CS11) | ( 1 << CS10);
	
	OCR1A = 12499;
	
	TCNT1 = 0; 
	
	TIMSK |= (1 << OCIE1A);
}

ISR(TIMER1_COMP_vect)
{
	sample_ready = 1;
}

uint8_t Timer1_IsSampleRead()
{
	if(sample_ready)
	{
		sample_ready = 0;
		return 1;
	}
	return 0;
}
