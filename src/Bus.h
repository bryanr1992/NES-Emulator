#pragma once
#include "CPU6502.h"
#include <array>
#include <cstdint>

class Bus {
public:
    Bus();//constructor
    ~Bus();//destructor

public://Devices connected to the Bus
    CPU6502 cpu;
    std::array<uint8_t, 64 * 1024> memory; //64KB

public://Bus read and write
    void Write(uint16_t add, uint8_t data );
    uint8_t Read(uint16_t add, bool readOnly=false);
};
