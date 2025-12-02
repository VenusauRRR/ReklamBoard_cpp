#ifndef MY_TIMER_H
#define MY_TIMER_H  

void my_timer_init(void);
ISR(TIMER1_COMPA_vect);
bool isMinuteEven();

#endif