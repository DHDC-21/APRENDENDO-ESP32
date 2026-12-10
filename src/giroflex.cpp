#include "giroflex.hpp"
#include <Arduino.h>
#include <iostream>


using namespace std;


void Giroflex::setupGiroflex(int pin1, int pin2) {
    _pin1 = pin1;
    _pin2 = pin2;
    pinMode(_pin1, OUTPUT);
    pinMode(_pin2, OUTPUT);
}

void Giroflex::voidGiroflex() {
    digitalWrite(_pin1, HIGH);
    digitalWrite(_pin2, LOW);
    delay(1000);
    digitalWrite(_pin1, LOW);
    digitalWrite(_pin2, HIGH);
    delay(1000);
}