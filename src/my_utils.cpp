#include <stdio.h>
#include "../include/lcd.h"
#include <util/delay.h>
#include <string.h>

void blink( HD44780 *lcd, char *text, int colIndex, int rowIndex){
    //column index: 0-15
    //row index: 0-1
    (*lcd).GoTo(colIndex,rowIndex);
    (*lcd).WriteText(text);
    _delay_ms(500);
    (*lcd).Clear();
    _delay_ms(500);
};

void scroll( HD44780 *lcd, char *text, int rowIndex){
    //row index: 0-1
    for (int i = 0; i < 16; i++)
    {
        (*lcd).GoTo(i,rowIndex);
        (*lcd).WriteText(text);
        _delay_ms(200);
        (*lcd).Clear();
    }
};

void scrollToLeft( HD44780 *lcd, char *text, int rowIndex){
    char buffer[16];
    int scroller = 0;
    for (size_t i = 0; i < strlen(text)+17; i++)
    {
        if (i < 16){
            lcd->GoTo(15-i,rowIndex);
        } else {
            lcd->GoTo(0,rowIndex);
        }
        if (i > 15){
            strncpy(buffer,text+scroller,16);
            lcd->WriteText(buffer);
            scroller += 1;
        } else {
            strncpy(buffer,text,16);
            lcd->WriteText(buffer);
        }
        _delay_ms(100);
        lcd->Clear();
    }
    lcd->WriteText(buffer);
    _delay_ms(500);
};