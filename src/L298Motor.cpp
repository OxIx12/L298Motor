#include "L298Motor.hpp"
#include <Arduino.h>

L298Motor::L298Motor(uint8_t pinIn1, uint8_t pinIn2, uint8_t pinEn, uint8_t chanel) // Lista de inicializacion
    : _in1(pinIn1), _in2(pinIn2), _en(pinEn), _chanel(chanel), _speed(0.0f) {}

void L298Motor::begin() {
    pinMode(_in1, OUTPUT);
    pinMode(_in2, OUTPUT);
    pinMode(_en, OUTPUT);

    // Configuracion inicial para ESP32 
    #if defined(ESP32)
        #if ESP_ARDUINO_VERSION_MAJOR >= 3
            ledcAttach(_en, 5000, 8); // 5kH, 8 bits
        #else 
            ledcSetup(_chanel, 5000, 8);
            ledcAttachPin(_en, _chanel);
        #endif
    #endif

    coast();
}

void L298Motor::setSpeed(float speed) {
    speed = constrain(speed, -1.0f, 1.0f); // Rango de valores [-1, 1]
    
    if(speed > 0) { // Giro en un sentido
        digitalWrite(_in1, HIGH); 
        digitalWrite(_in2, LOW);
    }
    else if(speed < 0) { // Giro en sentido contrario
        digitalWrite(_in1, LOW);
        digitalWrite(_in2, HIGH);
    }
    else if(speed == 0) { // Rueda libre 
        coast();
    }

    // En caso de usar ESP32
    float magnitude = (speed > 0.0f) ? speed : -speed;
    uint8_t duty = static_cast<uint8_t>(magnitude * 255.0f + 0.5f);
    writePwm(duty);

    // Velocidad actual
    _speed = speed;
}

void L298Motor::brake() {
    digitalWrite(_in1, LOW);
    digitalWrite(_in2, LOW);
    writePwm(255);
    _speed = 0.0f;
}

void L298Motor::coast() {
    writePwm(0);
    _speed = 0.0f;
}

float L298Motor::speed() const { // Velocidad actual
    return _speed;
}

// Configuracion de Pwm para ESP32
void L298Motor::writePwm(uint8_t duty) {
    #if defined(ESP32)
        #if ESP_ARDUINO_VERSION_MAJOR >= 3
            ledcWrite(_en, duty);
        #else
            ledcWrite(_chanel, duty);
        #endif
    #else
        analogWrite(_en, duty);
    #endif
}