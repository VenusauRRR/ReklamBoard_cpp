#ifndef MY_TIMER_H
#define MY_TIMER_H  

//time interrupt for 1 sec
void my_timer_init(void);
ISR(TIMER1_COMPA_vect);
//time interrupt for 1 ms
void my_millitimer_init(void);
ISR(TIMER0_COMPA_vect);

bool isMinuteEven();
unsigned long getMilliSec();


#endif