/*
 * pwm.h
 *
 * Created: 12/9/2026 6:24:52 PM
 *  Author: HP
 */ 


#ifndef PWM_H_
#define PWM_H_


#include <stdint.h>

void PWM_Init(void);

void PWM_SetDuty(uint8_t duty);

#endif /* PWM_H_ */