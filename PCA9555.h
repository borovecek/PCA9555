#ifndef PCA9555_H
#define PCA9555_H

#include <Arduino.h>
#include <Wire.h>

class PCA9555 {
public:
    PCA9555(uint8_t address = 0x20, TwoWire *wire = &Wire);

    bool begin();
    void setAddress(uint8_t address);

    void pinMode(uint8_t pin, uint8_t mode);
    void digitalWrite(uint8_t pin, uint8_t value);
    int  digitalRead(uint8_t pin);

    uint16_t readAll();
    void writeAll(uint16_t values);

private:
    void writeRegister(uint8_t reg, uint16_t value);
    uint16_t readRegister(uint8_t reg);

    uint8_t _address;
    TwoWire *_wire;
    uint16_t _config;  // 1 = input, 0 = output
    uint16_t _output;  // poslední zapsaný stav výstupů

    static const uint8_t REG_INPUT = 0x00;
    static const uint8_t REG_OUTPUT = 0x02;
    static const uint8_t REG_POLARITY = 0x04;
    static const uint8_t REG_CONFIG = 0x06;
};

#endif
