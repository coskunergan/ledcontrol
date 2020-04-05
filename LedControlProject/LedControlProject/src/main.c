/*
 * Atmega Led Control Software
 *
 *  Created on: March 13, 2020
 *      Author: COSKUN ERGAN
 */

#include "define.h"
#include <avr/io.h>
#include <util/delay.h>
#include <avr/wdt.h>
#include <avr/interrupt.h>
#include <stdbool.h>

uint8_t Led1_Duty=255;
uint8_t Led2_Duty=255;
uint8_t Led3_Duty=255;
uint8_t Led4_Duty=255;

volatile uint8_t Phease=0;

bool Power_On=false;

volatile uint8_t bit_timer=0;
volatile uint8_t bit_count=0;
volatile uint8_t recv_byte=0;
volatile uint8_t recv_bufferA[8];
volatile uint8_t recv_bufferB[8];
volatile uint8_t *buffer_ptr=0;

volatile uint8_t uart_header=0;
volatile uint8_t uart_data=0;
volatile uint8_t uart_timeout=0; 

void Init_INT1(void);
void Init_Timer(void);
void Init_Gpio(void);
void State_Process(void);
/***********************************/
ISR(INT1_vect)
{	
	cli();		
	bit_timer=0;
	bit_count++;
	recv_byte<<=1;
	if(SDA_READ)
	{
		recv_byte|=1;
	}
	if(bit_count == 47)
	{
		if(recv_byte==0xB8)
		{						
			buffer_ptr=recv_bufferA;
		}
		else if(recv_byte==0xC8)
		{
			buffer_ptr=recv_bufferB; 
		}
		else
		{
			buffer_ptr = 0;
		}						
	}
	else if(buffer_ptr != 0)
	{
		switch(bit_count)
		{
			case 56:			
			case 65:
			case 74:
			case 83:
			case 92:
			case 101:
			case 110:
			case 119:
			*buffer_ptr++=recv_byte;
			break;
			case 120:
				buffer_ptr=0;
				bit_count=0;	
				PIN_TOGGLE(LED_RED_PORT,LED_RED_PIN);
				break;
			default:			
			break;
		}
	}
	sei();
}
/***********************************/
ISR(TIMER0_OVF_vect)
{
	//TCNT0=160; // set ~100uSn period for 8MHz INT RC
	TCNT0=180;   // set ~80uSn period for 8MHz INT RC				
	Phease++;			
	if(	bit_timer++ > BIT_TIMER_TICK )
	{
		recv_byte=0;
		bit_count=0;
		buffer_ptr = 0;		
	}
	
	if(uart_timeout++ > UART_TIMEOUT_VALUE)
	{		
		uart_timeout=0;		
		uart_header=0;
	}
}
/***********************************/
ISR(USART_RXC_vect)
{
	uint8_t dummy=0;	
	if(UCSRA & (1 << RXC))
	{
		if(!(UCSRA & (1 << PE)))// parity check
		{			
			if(uart_header == 0x08)
			{
				PIN_TOGGLE(LED_RED_PORT,LED_RED_PIN);
				uart_data = UDR;
				if(uart_data != 0x0)
				{
					Power_On=true;
				}
				else
				{
					Power_On=false;				    
				}			
				uart_header=0;
			}
			else
			{			
				uart_header=UDR;
			}
		}
	}
	uart_timeout=0;
}
/***********************************/
void Init_INT1(void)
{
#ifdef MCU_ATMEGA8
	//below for atmega8 
	MCUCR |= ((1 << ISC11) | (1 << ISC10));    // set INT1 to rising edge
	GIMSK |= (1 << INT1);     // Turns on INT1
#endif	
#ifdef MCU_ATMEGA328P
	//below for atmega328 
	EICRA |= ((1 << ISC11) | (1 << ISC10));    // set INT0 to rising edge
	EIMSK |= (1 << INT1);     // Turns on INT1 	
#endif	
}
/***********************************/
void Init_Timer(void)
{
#ifdef MCU_ATMEGA8	
	//below for atmega8
	TIMSK |=(1 << TOIE0);
	TCCR0 |= (1 << CS01); 
#endif
#ifdef MCU_ATMEGA328P
	//below for atmega328 
	TIMSK0 |=(1 << TOIE0);
	TCCR0B |= (1 << CS00); 
#endif	
}
/***********************************/
void Init_Uart()
{	
	#ifdef MCU_ATMEGA8
	//below for atmega8
	/* Set Baudrate  */
	UBRRH = (UBRR_VAL>>8);
	UBRRL = (UBRR_VAL);
	/* Enable  Receiver */
	UCSRB = (1<<RXCIE)|(1<<RXEN); 		
	/* Set frame format: 8bit, 1stop, ODD parity  */
	UCSRC = (1<<URSEL)|(1<<UPM1)|(1<<UPM0)|(1<<UCSZ1)|(1<<UCSZ0);       
	#endif
	#ifdef MCU_ATMEGA328P
	//below for atmega328 	
 
	#endif
}
/***********************************/
void Init_Gpio(void)
{
	//1 = output, 0 = input	
	DDRB = 0b00100000;  // PB5 as Output
	DDRD = 0b11110000;  // PD0-PD1 as Output
	DDRC = 0b00001111;  // PC0-PC1-PC2-PC3-PC4-PC5 as Output    
    PORTD = 0b00000000; // Enabling Internal Pull-Up at PD2
	
	PIN_HIGH(LED_1A_PORT,LED_1A_PIN);
	PIN_HIGH(LED_2A_PORT,LED_2A_PIN);
	PIN_HIGH(LED_3A_PORT,LED_3A_PIN);
	PIN_HIGH(LED_4A_PORT,LED_4A_PIN);
}
/***********************************/
void State_Process(void)
{
	uint16_t temp;
	uint8_t *duty;
	uint8_t i;
	
	if(recv_bufferA[0]!=0 || recv_bufferA[4]!=0 || recv_bufferB[0]!=0 || recv_bufferB[4]!=0)// If any display segment is open, the device is on!
	{
		Power_On=true;	
		for(i=0;i<4;i++)
		{				
			switch(i)
			{
				case 0:
					temp=recv_bufferA[1];
					temp<<=8;
					temp|=recv_bufferA[2];				
					duty=&Led1_Duty;
				break;
				case 1:
					temp=recv_bufferA[5];
					temp<<=8;
					temp|=recv_bufferA[6];				
					duty=&Led2_Duty;
				break;
				case 2:
					temp=recv_bufferB[1];
					temp<<=8;
					temp|=recv_bufferB[2];				
					duty=&Led3_Duty;
				break;
				default:	
					temp=recv_bufferB[5];
					temp<<=8;
					temp|=recv_bufferB[6];							
					duty=&Led4_Duty;
				 break;
			}
			switch(temp)
			{
				case 0x0400: // set level 1
				*duty=10;
				break;
				case 0x0200: // set level 2
				*duty=150;
				break;			
				case 0x0100: // set level 3
				*duty=255;
				break;			
				case 0x0000: // level 0 
				*duty=0;
				break;			
				case 0x8000: // level 1 
				*duty=25;
				break;
				case 0xC000: // level 2 
				*duty=50;
				break;
				case 0xE000: // level 3
				*duty=75;
				break;
				case 0xF000: // level 4 
				*duty=100;
				break;
				case 0xF800: // level 5
				*duty=125;
				break;
				case 0xF801: // level 6 
				*duty=150;
				break;
				case 0xF803: // level 7
				*duty=175;
				break;																					
				case 0xF807: // level 8 				 	
				*duty=200;
				break;
				case 0xF887: // level 9
				*duty=255;
				break; 
				default:
				*duty=0;
				break;
			}
		}
	}
	else
	{
		Power_On=false;
	}
}
/***********************************/
int main (void)
{
	wdt_enable(WDTO_15MS);
	Init_Gpio();
	Init_Timer();
	//Init_INT1();	
	Init_Uart();
	sei();	

	while(1){
		wdt_reset();
		//State_Process();
		if(Power_On==true)
		{
			if(Led1_Duty > Phease)
			{
				PIN_HIGH(LED_1A_PORT,LED_1A_PIN);
				PIN_LOW(LED_1B_PORT,LED_1B_PIN);
			}
			else
			{
				PIN_LOW(LED_1A_PORT,LED_1A_PIN);
				PIN_HIGH(LED_1B_PORT,LED_1B_PIN);
			}
			if(Led2_Duty > Phease)
			{
				PIN_HIGH(LED_2A_PORT,LED_2A_PIN);
				PIN_LOW(LED_2B_PORT,LED_2B_PIN);
			}
			else
			{
				PIN_LOW(LED_2A_PORT,LED_2A_PIN);
				PIN_HIGH(LED_2B_PORT,LED_2B_PIN);
			}
			if(Led3_Duty > Phease)
			{
				PIN_HIGH(LED_3A_PORT,LED_3A_PIN);
				PIN_LOW(LED_3B_PORT,LED_3B_PIN);
			}
			else
			{
				PIN_LOW(LED_3A_PORT,LED_3A_PIN);
				PIN_HIGH(LED_3B_PORT,LED_3B_PIN);
			}
			if(Led4_Duty > Phease)
			{
				PIN_HIGH(LED_4A_PORT,LED_4A_PIN);
				PIN_LOW(LED_4B_PORT,LED_4B_PIN);
			}
			else
			{
				PIN_LOW(LED_4A_PORT,LED_4A_PIN);
				PIN_HIGH(LED_4B_PORT,LED_4B_PIN);
			}
		}
		else
		{
			PIN_LOW(LED_1A_PORT,LED_1A_PIN);
			PIN_LOW(LED_1B_PORT,LED_1B_PIN);
			PIN_LOW(LED_2A_PORT,LED_2A_PIN);
			PIN_LOW(LED_2B_PORT,LED_2B_PIN);
			PIN_LOW(LED_3A_PORT,LED_3A_PIN);
			PIN_LOW(LED_3B_PORT,LED_3B_PIN);
			PIN_LOW(LED_4A_PORT,LED_4A_PIN);
			PIN_LOW(LED_4B_PORT,LED_4B_PIN);
		}
	}	
}
/***********************************/