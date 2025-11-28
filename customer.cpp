#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "lcd.h"
#include "uart.h"
#include "customer.h"

void createMessage(Message *message)
{

    message[0].messageType = BLINK;
    strcpy(message[0].customerMessage, "Test\n");

    message[1].messageType = SCROLL;
    strcpy(message[1].customerMessage, "Test1\n");

    message[2].messageType = TEXT;
    strcpy(message[2].customerMessage, "Test2\n");
}
void testFunc()
{
    Message message[3];
    createMessage(message);
    char name[] = "Harry";
    Customer customer(name, 1000, message, 3);
}

Customer::Customer(char *name, int paid, Message messages[], int messageAmount)
{
    strcpy(this->customerName, name);
    for (int i = 0; i < messageAmount; i++)
    {
        this->messages[i] = messages[i];
    }
    this->paid = paid;
}

char *Customer::getName()
{
    return customerName;
}

Message Customer::getMessage(int index)
{
    return messages[index];
}

int Customer::getPaid()
{
    return paid;
}

int Customer::getDisplayIdx()
{
    return displayIdx;
}

int Customer::getMessageAmount(){
    return messageAmount;   
}

void Customer:: incrementDisplayIdx(){
    if (displayIdx == messageAmount)
    {
        displayIdx = 0;
        return;
    }
    displayIdx++;
    
}