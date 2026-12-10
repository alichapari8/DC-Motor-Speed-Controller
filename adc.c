#include <avr/io.h>
#include <stdint.h>

#include "adc.h"


void ADC_Init()
{
	DDRA &= ~(1 << PA0);
	PORTA &= ~(1 << PA0);
	//select Avcc as reference voltage
	ADMUX = (1 << REFS0);
	
	//enable adc
	// perscale  = 64;
	
	ADCSRA = (1<<ADEN) | (1 << ADPS2) | (1 << ADPS1);
}

uint16_t ADC_Read(uint8_t channel)
{
	//select ADC Channel
	ADMUX = (ADMUX & 0XE0)  | (channel & 0x07);
	
	// start conversion
	ADCSRA |= (1 << ADSC);
	
	// wait until conversion end
	while(ADCSRA & (1<<ADSC));
	
	//return adc
	return ADC;
	
	
}