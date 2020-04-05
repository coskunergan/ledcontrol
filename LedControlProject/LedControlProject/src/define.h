
#define F_CPU 8000000UL // Defining the CPU Frequency for Delay Calculation in delay.h 
#define BIT_TIMER_TICK 10

#define USART_BAUDRATE 17500

#define UBRR_VAL F_CPU/16/USART_BAUDRATE-1
#define UART_TIMEOUT_VALUE  20 

#define MCU_ATMEGA8
//#define MCU_ATMEGA328P

#define PIN_HIGH(port,pin)		port |= (1<<pin)
#define PIN_LOW(port,pin)		port &= ~(1<<pin)
#define PIN_TOGGLE(port,pin)	port ^= (1<<pin)

#define LED_RED_PORT  PORTB
#define LED_RED_PIN	  5

#define LED_1A_PORT   PORTC
#define LED_1A_PIN	  2

#define LED_1B_PORT   PORTC
#define LED_1B_PIN	  3

#define LED_2A_PORT   PORTC
#define LED_2A_PIN	  0

#define LED_2B_PORT   PORTC
#define LED_2B_PIN	  1

#define LED_3A_PORT   PORTD
#define LED_3A_PIN	  6

#define LED_3B_PORT   PORTD
#define LED_3B_PIN	  7

#define LED_4A_PORT   PORTD
#define LED_4A_PIN	  4

#define LED_4B_PORT   PORTD
#define LED_4B_PIN	  5

#define SDA_PORT   PORTD
#define SDA_PIN	   2
#define SDA_READ   (PIND &  (1 << SDA_PIN))

#define UART_RX_PORT  PORTD
#define UART_RX_PIN	  0

#define UART_TX_PORT  PORTD
#define UART_TX_PIN	  1