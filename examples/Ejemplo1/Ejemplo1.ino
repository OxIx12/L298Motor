#include <L298Motor.hpp>

// Para ESP32 2.x añadir canal PWM para cada uno
L298Motor motorA(7, 8, 9); // IN1, IN2, ENA
L298Motor motorB(4, 5, 6); // IN3, IN4, ENB

void setup() {
    motorA.begin();
    motorB.begin();
    
}

void loop() {
    motorA.setSpeed(0.5);
    motorB.setSpeed(-0.5);
}