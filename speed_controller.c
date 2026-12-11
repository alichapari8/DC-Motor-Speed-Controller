#include <stdint.h>
#include "speed_controller.h"

#define  KP 2

#define MIN_DUTY  0
#define MAX_DUTY  100

static int16_t error;
static uint8_t current_duty = 0;

void SpeedController_Init(void)
{
	error = 0;
	current_duty = 0;
}

uint8_t SpeedController_Update(
uint16_t target_rpm,
uint16_t actual_rpm
)
{
	int32_t output;

	error = (int16_t)target_rpm -
	(int16_t)actual_rpm;

	output = current_duty + (KP * error);

	if (output > MAX_DUTY)
	output = MAX_DUTY;

	if (output < 0)
	output = 0;

	current_duty = (int16_t)output;

	return (uint8_t)current_duty;
}