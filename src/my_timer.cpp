#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include <stdbool.h>
#include "../include/my_timer.h"

volatile uint16_t seconds = 0;
volatile unsigned long milisec = 0;

void my_timer_init(void){
    //Timer1 is used for counting 1 sec

    //set CTC mode
    TCCR1B |= (1 << WGM12);
    
    //set prescaler
    TCCR1B |= (1 << CS12) | (1 << CS10);

    //set compare value for 1 second
    OCR1A = 15624;

    // set time interrupt mask
    TIMSK1 |= (1 << OCIE1A);
}

void my_millitimer_init(void){
    //Timer0 is used for counting milli sec

    //set CTC mode
    TCCR0A |= (1 << WGM01);
    
    //set prescaler
    TCCR0B |= (1 << CS01) | (1 << CS00); 

    //set compare value for 1 milli second
    OCR0A = 249;

    // set time interrupt mask
    TIMSK0 |= (1 << OCIE0A);
}

//time interrupt for Timer1: 1 second
ISR(TIMER1_COMPA_vect) {
    seconds++;
}

//time interrupt for Timer0: milli second
ISR(TIMER0_COMPA_vect) {
    milisec++;
}

bool isMinuteEven(){
    int minute = seconds / 60;
    // printf("%lld", milisec)
    return (minute % 2 == 0);
}

unsigned long getMilliSec(){
    return milisec;
}