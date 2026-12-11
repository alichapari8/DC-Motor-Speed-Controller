/*
 * speed_controller.h
 *
 * Created: 12/11/2026 12:32:56 PM
 *  Author: HP
 */ 


#ifndef SPEED_CONTROLLER_H_
#define SPEED_CONTROLLER_H_

#include <stdint.h>

void SpeedController_Init(void);

uint8_t SpeedController_Updat(uint16_t target_rpm , uint16_t actual_rpm);


#endif /* SPEED_CONTROLLER_H_ */