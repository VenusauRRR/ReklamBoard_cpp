#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "include/lcd.h"
#include "include/uart.h"
#include "include/my_utils.h"
#include "include/createObejct.h"
#include "include/customer.h"
#include "include/random.h"
#include "include/my_timer.h"
#include "include/random_seed.hpp"

// https://wokwi.com/projects/416241646559459329

// PORTB B (digital pin 8 to 13)
// C (analog input pins)
// PORTD D (digital pins 0 to 7)
#define LED_PIN 2
#define BUTTON_PIN 1
#define BIT_SET(a, b) ((a) |= (1ULL << (b)))
#define BIT_CLEAR(a,b) ((a) &= ~(1ULL<<(b)))
#define BIT_FLIP(a,b) ((a) ^= (1ULL<<(b)))
#define BIT_CHECK(a,b) (!!((a) & (1ULL<<(b)))) 
#define BUTTON_IS_CLICKED(PINB,BUTTON_PIN) !BIT_CHECK(PINB,BUTTON_PIN)

#define CUSTOMER_AMOUNT 5

void displayMessage(HD44780 *lcd, Message message){
    switch(message.messageType){
        case SCROLL:
            scrollToLeft(lcd, (char*)(char*)message.customerMessage, 0);
            break;
        case BLINK:
            for(int i = 0; i <  5; i++){
                blink(lcd, (char*)message.customerMessage, 0,0);
            }
            break;
        case TEXT:
            (*lcd).WriteText((char*)message.customerMessage);
            _delay_ms(5 * 1000);
            break;
    }
}

int main(void){
    setup_seed();
    init_serial();
    my_timer_init();
    my_millitimer_init();
    sei();
    HD44780 lcd;

    lcd.Initialize(); // Initialize the LCD
    lcd.Clear();      // Clear the LCD

    Customer customerList[CUSTOMER_AMOUNT];
    fillCustomerList(customerList);

    Customer *displayCustomer = &customerList[getRandomCustomerIndex(customerList, CUSTOMER_AMOUNT)];
    Customer *prevDisplayCustomer = displayCustomer;
    unsigned long currentTime = getMilliSec();
    unsigned long prevTime = currentTime;
    while(1){
        currentTime = getMilliSec();
        if(currentTime - prevTime >= 20 * 1000){
            // Get random customer to display, making sure it's different from previous.
            displayCustomer = &customerList[getRandomCustomerIndex(customerList, CUSTOMER_AMOUNT)];
            if(prevDisplayCustomer == displayCustomer) continue;
            prevDisplayCustomer = displayCustomer;
            prevTime = currentTime;
        }
        
        // How to display the messages of the chosen customer.
        MessageOrder messageOrder = displayCustomer->getMessageOrder();
        if(messageOrder == RANDOM){
            int messageIndex = rand() % displayCustomer->getMessageAmount();
            displayMessage(&lcd, displayCustomer->getMessage(messageIndex));
        } else if(messageOrder == MINUTE){
            isMinuteEven() ? displayMessage(&lcd, displayCustomer->getMessage(0)) : displayMessage(&lcd, displayCustomer->getMessage(1)); 
        } else if(messageOrder == STATIC){
            displayMessage(&lcd, displayCustomer->getMessage(displayCustomer->getDisplayIdx()));
            displayCustomer->incrementDisplayIdx();
        }
        lcd.Clear();
    }
    return 0;
}