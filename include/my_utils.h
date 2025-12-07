#ifndef MY_UTILS_H
#define MY_UTILS_H

#include <stdio.h>
#include "lcd.h"

void blink( HD44780 *lcd, char *text, int colIndex, int rowIndex);
void scroll( HD44780 *lcd, char *text, int rowIndex);
void scrollToLeft( HD44780 *lcd, char *text, int rowIndex);

#endif