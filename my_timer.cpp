#include <avr/io.h>
#include <avr/interrupt.h>
#include "my_timer.h"
#include <stdio.h>
#include <stdbool.h>

volatile uint16_t seconds = 0;

void my_timer_init(void){
    //Timer1 is used for counting 1 sec

    //set CTC (clear timer on compare match: timer hits compare value)
    //turn on WGM12 (which is in TCCR1B register) controls CTC
    TCCR1B |= (1 << WGM12);
    
    //set prescaler (for TCCR1B)
    //TCCR1B has 3 clock select bits, CS12, CS11, CS10
    //Now TCCR1B becomes 101 in binary -> 1024
    TCCR1B |= (1 << CS12) | (1 << CS10);

    //set compare value for 1 second
    //Timer1 reset to 0 after hitting the compare value
    //OCR1B cannot reset to 0
    OCR1A = 15624;

    // Enable compare match interrupt
    // TIMSK1: timer interrupt mask for timer 1
    // OCIE1A: Output Compare Interrupt Enable Timer 1 Channel A
    TIMSK1 |= (1 << OCIE1A);
}

ISR(TIMER1_COMPA_vect) {
    // This runs every 1ms
    // Put your periodic code here
    seconds++;
}

bool isMinuteEven(){
    int minute = seconds / 60;
    return (minute % 2 == 0);
}

