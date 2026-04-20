/*
 * PWM0.c
 *
 * Created: 14/04/2026 21:45:54
 *  Author: josue
 */ 
#include "PWM0.h"
#include <avr/io.h>

void PWM0_init (void) {
	//SALIDA EN PD9
	DDRB |= (1<<DDB1);
	//NO INVERTIDO 
	TCCR1A = (1 << COM1A1) | (1<<WGM11); 
	// MODE FAST PMW MODE 14
	TCCR1B = (1<<WGM13) | (1<<WGM12) | (1<<WGM11);
	 
	ICR1 = 0x9C3F;
	OCR1A = 3000; 
	 
} 

void setSERVO(uint16_t adc){
	//ADC: 0-1023, SERVO: 2000-3000
	OCR1A = 1000 + (((uint32_t)adc*4000)/1023);
}
