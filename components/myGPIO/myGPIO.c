#include <stdio.h>
#include "myGPIO.h"
#include "driver/gpio.h"

int knop_huidig = 0;
int knop_vorig = 0;
int BUTTON_PIN = 5;

void myGPIO_LED_aan(int pin)
{
    gpio_set_level(pin, 1);
}
void myGPIO_LED_uit(int pin){
    gpio_set_level(pin, 0);
}
void myGPIO_LED_toggle(int pin)
{
    int current_level = gpio_get_level(pin);
    gpio_set_level(pin, !current_level);
}
void myGPIO_LED_setup(int pin)
{
    gpio_reset_pin(pin);
    gpio_set_direction(pin, GPIO_MODE_OUTPUT);
}



void myGPIO_LED_write_value(int pin , int value); 

void myGPIO_knop_setup(int pin){
    gpio_reset_pin(pin);
    gpio_set_direction(pin, GPIO_MODE_INPUT);
}


int myGPIO_knop_read(int pin){
     return gpio_get_level(pin);
}



int myGPIO_knop_flank(int pin){
    knop_huidig = knop_vorig;
    knop_huidig = myGPIO_knop_read(BUTTON_PIN);
    if(knop_huidig == 0 && knop_vorig == 1){

        return 1;
    }
    return 0;
}






