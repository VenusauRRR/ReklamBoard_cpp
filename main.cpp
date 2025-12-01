#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include <stdbool.h>
#include "lcd.h"
#include "uart.h"
#include "my_utils.h"
#include "createObejct.h"
#include "customer.h"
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

int main(void){
    init_serial();
    HD44780 lcd;

    lcd.Initialize(); // Initialize the LCD
    lcd.Clear();      // Clear the LCD

    // lcd.WriteText((char *)"Hej hej");
    printf("Hej hej\n");
    int r = 12;
    printf("Hej 2 %d\n",r);

    Customer customerList[5];
    fillCustomerList(customerList);

    for(int i = 0; i < 5; i++)
    {
        printf("Namn: %s MessageOrder: %d \n",customerList[i].getName(), customerList[i].getMessageOrder());
    }    // // //Sätt till INPUT_PULLUP
    // BIT_CLEAR(DDRB,BUTTON_PIN); // INPUT MODE
    // BIT_SET(PORTB,BUTTON_PIN); 

    // DATA DIRECTION = avgör mode
    // om output så skickar vi  1 eller 0 på motsvarande pinne på PORT
    // om input så läser vi  1 eller 0 på motsvarande pinne på PIN
    //bool blinking = false;
    while(1){
        // //text blinks at column index 5, row 0
        // blink(&lcd, "yoyo", 5, 0);

        //text scrolls at row 1
        scroll(&lcd, "yeah", 1);
    }
    return 0;
}
