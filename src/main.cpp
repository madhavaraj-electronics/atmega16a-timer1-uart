#define F_CPU 10000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <stdint.h>
#include <uart_transmit.h>
#include <stdlib.h>

int main(void)
{
    UART_Start();

    char value[20];
    uint16_t count;
    double time;
    char total_time[20];

    // Timer1 Normal Mode
    TCCR1A = 0x00;
    TCCR1B = 0x00;

    // Reset counter
    TCNT1 = 0;

    TCCR1B = (1 << CS10);
    _delay_us(5000);
    count = TCNT1;
    while (1)
    {
      
      time = count/(1000000.0);
      //sprintf(value, "%u", count);
      dtostrf(time,0,3,total_time);
      UART_Send(total_time);
      _delay_ms(300);
      //UART_Send(total_time);
    }
    
  
  
}