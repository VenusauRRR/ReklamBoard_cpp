#include <stdio.h>
#include "lcd.h"
#include <util/delay.h>

void blink( HD44780 *lcd, char *text, int colIndex, int rowIndex){
    //column index: 0-15
    //row index: 0-1
    (*lcd).GoTo(colIndex,rowIndex);
    (*lcd).WriteText(text);
    _delay_ms(500);
    (*lcd).Clear();
    _delay_ms(500);
    };