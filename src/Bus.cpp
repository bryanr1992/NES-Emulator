#include "Bus.h"

Bus::Bus() {

    //zero-out memory
    for (auto &i : memory) {
        i = 0x00;
    }

    //connect the cpu to the bus
    cpu.ConnectBus(this);
}

Bus::~Bus() {

}

void Bus::Write(uint16_t add, uint8_t data) {
    //guard address namespace
    if (add >= 0x0000 && add <= 0xFFFF) {
        memory[add] = data;//write data
    }
}

uint8_t Bus::Read(uint16_t add, bool readOnly) {
    //guard address space
    if (add >= 0x0000 && add <= 0xFFFF) {
        return memory[add];
    }

    return 0x00;
   
}
