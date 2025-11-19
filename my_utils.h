#ifndef MY_UTILS_H
#define MY_UTILS_H

#include <stdio.h>
#include "lcd.h"

void blink( HD44780 *lcd, char *text, int colIndex, int rowIndex);

#endif