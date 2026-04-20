/*
 * PMW2.c
 *
 * Created: 15/04/2026 13:07:11
 *  Author: josue
 */ 

#include "PMW2.h"
#include <avr/io.h>
#include <stdint.h>


void PMW2_init(void){
	//salida en PB3
	DDRB |= (1<<DDB3);
	//No invertido: FAST
	TCCR2A = (1<<COM2A1) | (1<<WGM21) | (1<<WGM20);
	//PRESCALER 1024
	TCCR2B = (1<<CS22) | (1<<CS21) | (1<<CS20);
	
	OCR2A = 23; // 1.5 ms/ 0.064ms
}

void ServoPMW2(uint16_t adc){
	OCR2A = 8 + (((uint32_t)adc*31)/1023);
}