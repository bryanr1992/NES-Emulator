#include "Bus.h"
#include "CPU6502.h"

CPU6502::CPU6502() {

}

CPU6502::~CPU6502() {

}

uint8_t CPU6502::Read(uint16_t add) {
    return bus->Read(add, false);
}

void CPU6502::Write(uint16_t add, uint8_t data) {
    bus->Write(add, data);
}
