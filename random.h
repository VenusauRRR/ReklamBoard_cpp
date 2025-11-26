#ifndef RANDOM_H
#define RANDOM_H
#include "customer.h"

void getChances(Customer *customers, int customer_amount);
int getRandom(Customer* customers, int customer_amonunt);
int getRandomIdx(Customer *customers, int customer_amount);

#endif