/*
 * PMW2.h
 *
 * Created: 15/04/2026 13:06:57
 *  Author: josue
 */ 


#ifndef PMW2_H_
#define PMW2_H_
#include <avr/io.h>
#include <stdint.h>

void PMW2_init(void);
void ServoPMW2(uint16_t adc);

#endif /* PMW2_H_ */