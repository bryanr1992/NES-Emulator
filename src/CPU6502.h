#pragma once
#include<cstdint>

class Bus;//forward declare the bus

class CPU6502 {
public:
    CPU6502();
    ~CPU6502();
    
    void ConnectBus (Bus *n) {
        bus = n;
    }

private:
    Bus *bus = nullptr;

private:
    void Write(uint16_t add, uint8_t data);
    uint8_t Read(uint16_t add, bool readOnly = false);
};
