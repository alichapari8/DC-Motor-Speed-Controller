
#define F_CPU 8000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#include "adc.h"
#include "pwm.h"
#include "interrupt.h"


int main(void)
{
	uint16_t adc_value;
	uint8_t duty;

	uint8_t motor_enabled = 1;

	// Motor direction pins
	DDRD |= (1 << PD0) | (1 << PD1);

	PORTD |= (1 << PD0);
	PORTD &= ~(1 << PD1);

	// Initialize modules
	ADC_Init();
	PWM_Init();
	Interrup_Init();

	while (1)
	{
		// Check button event
		if (Interrupt_GetButtonEvent())
		{
			// Debounce delay
			_delay_ms(20);

			// Confirm button is still pressed
			if (!(PIND & (1 << PD2)))
			{
				// Toggle motor state
				motor_enabled = !motor_enabled;

				// Wait for button release
				while (!(PIND & (1 << PD2)));

				// Release debounce
				_delay_ms(20);
			}

			// Enable button interrupt again
			Interrupt_RearmButton();
		}

		// Read potentiometer
		adc_value = ADC_Read(0);

		// Convert ADC to percentage
		duty = ((uint32_t)adc_value * 100U) / 1023U;

		// Control motor
		if (motor_enabled)
		{
			PWM_SetDuty(duty);
		}
		else
		{
			PWM_SetDuty(0);
		}
	}
}
