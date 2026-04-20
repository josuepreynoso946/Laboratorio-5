/*
 * Laboratorio 5.c
 *
 * Created: 15/12/2026
 * Author : josue
 */ 
/****************************************/
// Encabezado (Libraries)
#define F_CPU 16000000UL
#include <avr/io.h>
#include "PWM0.h"
#include "PMW2.h"
/****************************************/
// Function prototypes
void ADC_init (void); 
uint16_t leerADC(uint8_t canal);
/****************************************/
// Main Function
int main(void)
{
	/* Replace with your application code */
	ADC_init();
	PWM0_init();
	PMW2_init();
	
	while (1)
	{ 
		uint16_t POT = leerADC(0);
		setSERVO(POT);
		
		uint16_t POT2 = leerADC(1);
		ServoPMW2(POT2);
		
	}
}
/****************************************/
// NON-Interrupt subroutines
void ADC_init (void){
	ADMUX = (1<<REFS0);	
	ADCSRA = (1<<ADEN) | (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0);
}
uint16_t leerADC(uint8_t canal)
{
	canal &= 0x07;
	ADMUX =(ADMUX & 0xF0) | canal; 
	ADCSRA |= (1 << ADSC); // Iniciar conversión
	while (ADCSRA & (1 << ADSC)); // Esperar a que termine la medición
	return ADC;
}
/****************************************/
// Interrupt routines