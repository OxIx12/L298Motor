#pragma once
#include <stdint.h>

class L298Motor {
    public:
        L298Motor(uint8_t pinIn1, uint8_t pinIn2, uint8_t pinEn, uint8_t chanel=0);

        void begin();                   // Configura pines y PWM
        void setSpeed(float speed);     // -1.0 (reversa) a +1.0 (adelante)
        void brake();                   // Freno: IN1 == IN2, EN en alto
        void coast();                   // Rueda libre: EN en bajo
        
        float speed() const;            // Ultima velocidad pedida

    private:
        uint8_t _in1, _in2, _en, _chanel;
        float   _speed;

        void writePwm(uint8_t duty);    // Aisla Arduino vs ESP32
};