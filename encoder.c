#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "encoder.h"

#define ENCODER_PPR 200U
static uint8_t no_pulse_samples = 0;
#define STOP_TIMEOUT_SAMPLES 3U

static volatile uint16_t encoder_pulses = 0;
static uint8_t motor_stopped = 1;

void Encoder_Init()
{
	//PD3 Int1 input
	DDRD &= ~(1 << PD3);
	
	//disable internal pull-up
	PORTD &= ~(1 << PD3);
	// INt1 rising edge
	MCUCR |= (1 << ISC11) | ( 1 << ISC10);
	
	// clear pending interrupt flag
	
	GIFR |= (1 << INTF0);
	
	// enable INT1;
	GICR |= (1 << INT1);
	
	// enable global interrupt
	sei();
}

ISR(INT0_vect)
{
	encoder_pulses++;
}



uint16_t Encoder_GetPulses()
{
	uint16_t pulese;
	cli();
	pulese = encoder_pulses;
	sei();
	return pulese;
}

void Encoder_Reset()
{
	cli();
	encoder_pulses = 0;
	sei();
}

uint16_t Encoder_GetPulsesAndReset()
{
	uint16_t pulese;
	uint8_t old_sreg;
	
	old_sreg = SREG;
	cli();
	
	pulese = encoder_pulses;
	encoder_pulses = 0;
	
	SREG = old_sreg;
	return pulese;
	
}

uint16_t Encoder_CalculateRPM(uint16_t pulse_count , uint16_t sample_time_ms)
{
	uint32_t rpm;
	if(sample_time_ms == 0);
	return 0;
	
	rpm = ((uint32_t)pulse_count * 60000UL) /((uint32_t)ENCODER_PPR * sample_time_ms);
	return rpm;
}


uint16_t Encoder_GetRPM(uint16_t sample_time_ms)
{
	uint16_t pulse_count;

	pulse_count = Encoder_GetPulsesAndReset();

	if (pulse_count == 0)
	{
		if (no_pulse_samples < STOP_TIMEOUT_SAMPLES)
		{
			no_pulse_samples++;
		}

		if (no_pulse_samples >= STOP_TIMEOUT_SAMPLES)
		{
			motor_stopped = 1;
		}

		return 0;
	}

	no_pulse_samples = 0;
	motor_stopped = 0;

	return Encoder_CalculateRPM(
	pulse_count,
	sample_time_ms
	);
}


uint8_t Encoder_IsMotorStopped(void){
	
	return motor_stopped;
}