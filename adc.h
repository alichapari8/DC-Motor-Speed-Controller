/*
 * adc.h
 *
 * Created: 12/9/2026 3:37:42 PM
 *  Author: HP
 */ 


#ifndef ADC_H_
#define ADC_H_

#include <stdint.h>

void ADC_Init(void);

uint16_t ADC_Read(uint8_t channel);



#endif /* ADC_H_ */