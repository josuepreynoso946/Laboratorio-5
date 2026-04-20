/*
 * PWM0.h
 *
 * Created: 14/04/2026 21:44:02
 *  Author: josue
 */ 


#ifndef PWM0_H_
#define PWM0_H_
#include <stdint.h>

void PWM0_init(void);
void setSERVO(uint16_t adc);

#endif /* PWM0_H_ */