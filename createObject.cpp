#include "customer.h"


void fillCustomerList(Customer *customerList){
    
    Message messages[3];



    strcpy(messages[0].customerMessage, "Köp Bil hos Harry");
    messages[0].messageType = SCROLL;
    strcpy(messages[1].customerMessage, "En god bilaffär(för Harry!)");
    messages[1].messageType = TEXT;
    strcpy (messages[2].customerMessage,"Hederlige Harrys Bilar");
    messages[2].messageType = BLINK;

    customerList[0] = Customer((char*)"Hederlige Harrys Bilar",5000, messages, 3, RANDOM);

    strcpy(messages[0].customerMessage, "Köp paj hos Farmor Anka");
    messages[0].messageType = SCROLL;
    strcpy(messages[1].customerMessage, "Skynda mårten äter all paj");
    messages[1].messageType = TEXT;

    customerList[1] = Customer((char*)"Farmor Ankas Pajer AB",3000,messages,2,RANDOM);
    
    strcpy(messages[0].customerMessage, "Låt Petter bygga åt dig");
    messages[0].messageType = SCROLL;
    strcpy(messages[1].customerMessage, "Bygga svart? Ring Petter");
    messages[1].messageType = TEXT;

    customerList[2] = Customer((char*)"Svarte Petters Svartbyggen",1500,messages,2,MINUTE);
    
    strcpy(messages[0].customerMessage, "Mysterier? Ring Långben");
    messages[0].messageType = TEXT;
    strcpy(messages[1].customerMessage, "Långben fixar biffen");
    messages[1].messageType = TEXT;

    customerList[3] = Customer((char*)"Långbens detektivbyrå",4000,messages,2,STATIC);

    strcpy(messages[0].customerMessage, "Synas här? IOT:s Reklambyrå");
    messages[0].messageType = TEXT;

    customerList[4] =  Customer((char*)"IOT",1000,messages,1,STATIC);
}
