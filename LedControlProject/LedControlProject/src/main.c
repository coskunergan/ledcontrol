/*
 * Atmega Led Control Software
 *
 *  Created on: March 13, 2020
 *      Author: COSKUN ERGAN
 */

#include "define.h"
#include <util/delay.h>
#include <avr/io.h>
#include <interrupt.h>
#include <avr/wdt.h>

unsigned char Led1_Duty=10;
unsigned char Led2_Duty=100;
unsigned char Led3_Duty=200;
unsigned char Led4_Duty=0;

volatile unsigned char Phease=0;

/***********************************/
ISR(INT0_vect)
{	
	cli();
	PIN_TOGGLE(LED_RED_PORT,LED_RED_PIN);
	sei();
}
/***********************************/
ISR(TIMER0_COMPA_vect)
{
	Phease++;	
}
/***********************************/
void init_INT0()
{
	EICRA |= ((1 << ISC01) | (1 << ISC00));    // set INT0 to rising edge
	EIMSK |= (1 << INT0);     // Turns on INT0
}
/***********************************/
void init_timer()
{
	TCCR0A |= (1 << WGM01);	
//	OCR0A = 0xFF; //Period 16.4mSn
//	OCR0A = 0x9C; //Period 10mSn	
//	OCR0A = 0x0E; //Period 960uSn
	OCR0A = 0x00; //Period 64uSn
	TIMSK0 |= (1 << OCIE0A);
	TCCR0B |= (1 << CS02)|(1 << CS00);
}
/***********************************/
void init_gpio()
{
	DDRB = 0b00100000;  // PB5 as Output
	DDRD = 0b00000011;  // PD0-PD1 as Output
	DDRC = 0b00111111;  // PC0-PC1-PC2-PC3-PC4-PC5 as Output    
    PORTD = 0b00000100; // Enabling Internal Pull-Up at PD2
	
	PIN_HIGH(LED_1A_PORT,LED_1A_PIN);
	PIN_HIGH(LED_2A_PORT,LED_2A_PIN);
	PIN_HIGH(LED_3A_PORT,LED_3A_PIN);
	PIN_HIGH(LED_4A_PORT,LED_4A_PIN);
}
/***********************************/
int main (void)
{
	wdt_enable(WDTO_15MS);
	init_gpio();
	init_timer();
	init_INT0();	
	sei();	
	
	while(1){
		wdt_reset();
		if(Led1_Duty>0 && Phease>Led1_Duty)
		{
			PIN_LOW(LED_1A_PORT,LED_1A_PIN);
			PIN_HIGH(LED_1B_PORT,LED_1B_PIN);
		}
		else
		{
			PIN_HIGH(LED_1A_PORT,LED_1A_PIN);
			PIN_LOW(LED_1B_PORT,LED_1B_PIN);
		}
		if(Led2_Duty>0 && Phease>Led2_Duty)
		{
			PIN_LOW(LED_2A_PORT,LED_2A_PIN);
			PIN_HIGH(LED_2B_PORT,LED_2B_PIN);
		}
		else
		{
			PIN_HIGH(LED_2A_PORT,LED_2A_PIN);
			PIN_LOW(LED_2B_PORT,LED_2B_PIN);
		}
		if(Led3_Duty>0 && Phease>Led3_Duty)
		{
			PIN_LOW(LED_3A_PORT,LED_3A_PIN);
			PIN_HIGH(LED_3B_PORT,LED_3B_PIN);
		}
		else
		{
			PIN_HIGH(LED_3A_PORT,LED_3A_PIN);
			PIN_LOW(LED_3B_PORT,LED_3B_PIN);
		}
		if(Led4_Duty>0 && Phease>Led4_Duty)
		{
			PIN_LOW(LED_4A_PORT,LED_4A_PIN);
			PIN_HIGH(LED_4B_PORT,LED_4B_PIN);
		}
		else
		{
			PIN_HIGH(LED_4A_PORT,LED_4A_PIN);
			PIN_LOW(LED_4B_PORT,LED_4B_PIN);
		}
	}	
}
/***********************************/