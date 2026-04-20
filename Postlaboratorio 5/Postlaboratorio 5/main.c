/*
 * Postlaboratorio 5.c
 *
 * Created: 15/12/2026
 * Author : josue
 */ 
/****************************************/
// Encabezado (Libraries)
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include "PWM0.h"
#include "PMW2.h"

volatile uint8_t contadorPWM = 0;
volatile uint8_t duty = 128;

/****************************************/
// Function prototypes
void ADC_init (void); 
uint16_t leerADC(uint8_t canal);
void PWMmanual(void);
/****************************************/
// Main Function

int main(void)
{
	/* Replace with your application code */
	ADC_init();
	PWM0_init();
	PMW2_init();
	PWMmanual();
	
	while (1)
	{ 
		uint16_t POT = leerADC(0);
		setSERVO(POT);
		
		uint16_t POT2 = leerADC(1);
		ServoPMW2(POT2);
		
		uint16_t POT3 =leerADC(2);
		uint8_t newcycle = POT3/4; 
		
		cli();
		duty = newcycle;
		sei();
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
void PWMmanual(void){
	DDRB |= (1<<DDB0);
	//CTC
	TCCR0A = (1<<WGM01);
	//TOPE
	OCR0A = 39;
	//Compare A
	TIMSK0 = (1<<OCIE0A);
	//Prescaler 8 
	TCCR0B = (1<<CS01);
	
	sei();	
}
/****************************************/
// Interrupt routines
ISR(TIMER0_COMPA_vect){
	contadorPWM++; 
	
	if (contadorPWM < duty){
		PORTB |= (1<<PORTB0);
	}
	else{
		PORTB &= ~(1<<PORTB0);
	}
} 

