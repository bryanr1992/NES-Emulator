#pragma once
#include<cstdint>

class Bus;//forward declare the bus

class CPU6502 {
public:
    CPU6502();
    ~CPU6502();
public://bit 0 to bit 7
    enum FLAGS {
        C = (1 << 0), // Carry bit
        Z = (1 << 1), // Zero
        I = (1 << 2), // Disable Interrupts
        D = (1 << 3), // Decimal mode
        B = (1 << 4), // Break
        U = (1 << 5), // Ignored by documentation https://www.masswerk.at/6502/6502_instruction_set.html#ORA
        V = (1 << 6), // Overflow
        N = (1 << 7), // Negative
    };

    uint16_t pc = 0x0000; // Program counter
    uint8_t ac = 0x00; // Accumulator
    uint8_t x = 0x00; // X register
    uint8_t y = 0x00; // Y register
    uint8_t status = 0x00; // Status register
    uint8_t stkp = 0x00; // Stack pointer

    void ConnectBus (Bus *n) {
        bus = n;
    }

private:
    Bus *bus = nullptr;

private:
    void Write(uint16_t add, uint8_t data);
    uint8_t Read(uint16_t add);
};
