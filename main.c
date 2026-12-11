
#define F_CPU 8000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "adc.h"
#include "pwm.h"
#include "encoder.h"
#include "timer1.h"
#include "speed_controller.h"

#define MAX_TARGET_RPM 200U


int main (void)
{
	
	   uint16_t adc_value;
	   uint16_t target_rpm;
	   uint16_t actual_rpm;

	   uint8_t duty;
	   
	   // motor direction
	   DDRD |= (1 << PD0) | (1 << PD1);

	   PORTD |= (1 << PD0);
	   PORTD &= ~(1 << PD1);
	   
	   
	   // initialize modules
	    ADC_Init();
	    PWM_Init();
	    Encoder_Init();
	    Timer1_Init();
	    SpeedController_Init();

	    sei();
		
		while(1)
		{
			if(Timer1_IsSampleRead())
			{
				// read potentiometer
				adc_value = ADC_Read(0);
				
				target_rpm =
				((uint32_t)adc_value * MAX_TARGET_RPM) / 1023U;
				
				// read actual motor speed;
				 actual_rpm = Encoder_GetRPM(100);
				 
				 // stop motor if requested speed is zero
				 
				  if (target_rpm == 0)
				  {
					  duty = 0;
					  SpeedController_Init();
				  }
				  else if (Encoder_IsMotorStopped())
				  {
					  duty = 0;
				  }
				  else
				  {
					  duty = SpeedController_Update(
					  target_rpm,
					  actual_rpm
					  );
				  }
				
				PWM_SetDuty(duty);
				
				
			}
			
			
		}
		
		
		
		
	
	
	
}