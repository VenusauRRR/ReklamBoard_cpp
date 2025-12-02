#include <avr/io.h>
#include <avr/interrupt.h>
#include "my_timer.h"
#include <stdio.h>
#include <stdbool.h>

volatile uint16_t seconds = 0;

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

ISR(TIMER1_COMPA_vect) {
    seconds++;
}

bool isMinuteEven(){
    int minute = seconds / 60;
    return (minute % 2 == 0);
}

