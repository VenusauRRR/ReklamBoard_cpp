#include <stdlib.h>
#include <stdbool.h>
#include "../include/customer.h"

int getRandomCustomerIndex(Customer *customers, int customer_amount){
    int total = 0;
    for(int i = 0; i < customer_amount; i++){
        total += customers[i].getPaid();
    }

    int diceRoll = rand() % total;
    int idx_counter = rand() % customer_amount;
    while(diceRoll > 0){
        diceRoll -= customers[idx_counter].getPaid();
        if(diceRoll <= 0) return idx_counter;

        idx_counter++;
        if(idx_counter == customer_amount) idx_counter = 0;
    }
    return customer_amount;
}