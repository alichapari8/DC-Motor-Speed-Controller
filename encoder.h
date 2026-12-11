/*
 * encoder.h
 *
 * Created: 12/10/2026 12:11:51 PM
 *  Author: HP
 */ 


#ifndef ENCODER_H_
#define ENCODER_H_

#include <stdint.h>

void Encoder_Init(void);

uint16_t Encoder_GetPulses(void);

void Encoder_Reset(void);

uint16_t Encoder_GetPulsesAndReset(void);

uint16_t Encoder_CalculateRPM(uint16_t pulse_count , uint16_t sample_time_ms);

uint16_t Encoder_GetRPM(uint16_t smaple_time_ms);

uint8_t Encoder_IsMotorStopped(void);


#endif /* ENCODER_H_ */