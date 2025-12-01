#ifndef COUSTOMER_H
#define COUSTOMER_H
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#define MAX_CHARS 33
enum MessageType
{
    TEXT,
    BLINK,
    SCROLL,
};

typedef struct
{
    char customerMessage[MAX_CHARS];
    MessageType messageType;

} Message;

void createMessage(Message &message);

void testFunc();

class Customer
{
private:
    char customerName[MAX_CHARS];
    Message messages[3];
    int paid;
    int messageAmount;
    int displayIdx;


public:
    Customer();
    Message getMessage(int index);
    char *getName();
    int getPaid();
    int getDisplayIdx();
    int getMessageAmount();
    void incrementDisplayIdx();
    Customer(char *name, int paid, Message messages[], int messageAmount);
};


#endif