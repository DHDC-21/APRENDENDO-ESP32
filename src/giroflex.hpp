#ifndef GIROFLEX_HPP
#define GIROFLEX_HPP

class Giroflex {
public:
    void setupGiroflex(int pin1, int pin2);
    void voidGiroflex();
    
private:
    int _pin1;
    int _pin2;
};
#endif