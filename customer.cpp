#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "lcd.h"
#include "uart.h"
#include "customer.h"

// Customer customer;
// void createCust(){
//     char name[MAX_CHARS] = "Harrys bilar";
//     strcpy(customer.customerName,name);

// }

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
    Customer customer(name, message, 1000);
    customer.setChance(0.5);
    printf("Cust name : %s \nCust mess :  %s\nCust paid : %d \nCust chance %f\n",customer.getName(),customer.getMessage(0).customerMessage,customer.getPaid(),customer.getChance());
    printf("Cust name : %s \nCust mess2 :  %s\nCust paid : %d \nCust chance %f\n",customer.getName(),customer.getMessage(1).customerMessage,customer.getPaid(),customer.getChance());
    printf("Cust name : %s \nCust mess3 :  %s\nCust paid : %d \nCust chance %f\n",customer.getName(),customer.getMessage(2).customerMessage,customer.getPaid(),customer.getChance());
    
}

Customer::Customer(char *name, Message messages[], int paid)
{
    
    strcpy(this->customerName, name);
    for (int i = 0; i < 3; i++)
    {
        this->messages[i] = messages[i];
    }
    this->paid = paid;
    this->chance = 0.0f;
    
   
}

char* Customer::getName (){
    return customerName;
    
}

Message Customer::getMessage (int index){
    return messages[index];
    
}

int Customer::getPaid(){
    return paid;
}

float Customer::getChance(){
    return chance;

}
void Customer::setChance(double chance){
    this->chance = chance;
}