#include "PCA9555.h"

PCA9555::PCA9555(uint8_t address, TwoWire *wire) {
    _address = address;
    _wire = wire;
    _config = 0xFFFF; // defaultně vše vstupy
    _output = 0x0000;
}

bool PCA9555::begin() {
    _wire->begin();
    writeRegister(REG_CONFIG, _config);
    writeRegister(REG_OUTPUT, _output);
    return true;
}

void PCA9555::setAddress(uint8_t address) {
    _address = address;
}

void PCA9555::pinMode(uint8_t pin, uint8_t mode) {
    if (pin > 15) return;
    if (mode == INPUT) {
        _config |= (1 << pin);
    } else {
        _config &= ~(1 << pin);
    }
    writeRegister(REG_CONFIG, _config);
}

void PCA9555::digitalWrite(uint8_t pin, uint8_t value) {
    if (pin > 15) return;
    if (value == HIGH) {
        _output |= (1 << pin);
    } else {
        _output &= ~(1 << pin);
    }
    writeRegister(REG_OUTPUT, _output);
}

int PCA9555::digitalRead(uint8_t pin) {
    if (pin > 15) return LOW;
    uint16_t input = readRegister(REG_INPUT);
    return (input & (1 << pin)) ? HIGH : LOW;
}

uint16_t PCA9555::readAll() {
    return readRegister(REG_INPUT);
}

void PCA9555::writeAll(uint16_t values) {
    _output = values;
    writeRegister(REG_OUTPUT, _output);
}

void PCA9555::writeRegister(uint8_t reg, uint16_t value) {
    _wire->beginTransmission(_address);
    _wire->write(reg);
    _wire->write(value & 0xFF);
    _wire->write((value >> 8) & 0xFF);
    _wire->endTransmission();
}

uint16_t PCA9555::readRegister(uint8_t reg) {
    _wire->beginTransmission(_address);
    _wire->write(reg);
    _wire->endTransmission(false);

    _wire->requestFrom(_address, (uint8_t)2);
    uint16_t value = _wire->read();
    value |= (_wire->read() << 8);
    return value;
}
