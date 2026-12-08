#include "Bus.h"
#include "CPU6502.h"

CPU6502::CPU6502() {
    using a = CPU6502;
    //The table is a big initializer list of initializers lists
    //it matches the 16 x 16 table of instructions of the 6502: https://www.masswerk.at/6502/6502_instruction_set.html
    // The ??? are instructions not present on the NES or illegal opcodes
    lookup = {
        { "BRK", &a::IMM, &a::BRK, 7 }, { "ORA", &a::IZX, &a::ORA, 6 }, { "???", &a::IMP, &a::XXX, 2}, { "???", &a::IMP, &a::XXX,8 }, { "???", &a::IMP, &a::NOP, 3 }, { "ORA", &a::ZP0, &a::ORA, 3 }, { "ASL", &a::ZP0, &a::ASL, 5 }, { "???", &a::IMP, &a::XXX, 5 }, { "PHP", &a::IMP, &a::PHP, 3 }, { "ORA", &a::IMM, &a::ORA, 2 }, {"ASL", &a::IMP, &a::ASL, 2 }, { "???", &a::IMP, &a::XXX, 2 }, { "???", &a::IMP, &a::NOP, 4 }, { "ORA", &a::ABS, &a::ORA, 4 }, { "ASL", &a::ABS, &a::ASL, 6 }, { "???", &a::IMP, &a::XXX, 6 },
        { "BPL", &a::REL, &a::BPL, 2 }, { "ORA", &a::IZY, &a::ORA, 5 }, { "???", &a::IMP, &a::XXX, 2 }, {"???", &a::IMP, &a::XXX, 8 }, { "???", &a::IMP, &a::NOP, 4 }, { "ORA", &a::ZPX, &a::ORA, 4 }, {"ASL", &a::ZPX, &a::ASL, 6 }, {"???", &a::IMP, &a::XXX, 6 }, { "CLC", &a::IMP, &a::CLC, 2 }, { "ORA", &a::ABY, &a::ORA, 4 }, { "???", &a::IMP, &a::NOP, 2 }, { "???", &a::IMP, &a::XXX, 7 }, { "???", &a::IMP, &a::NOP, 4 }, { "ORA", &a::ABX, &a::ORA, 4 }, { "ASL", &a::ABX, &a::ASL, 7 }, { "???", &a::IMP, &a::XXX, 7 },
        {"JSR", &a::ABS, &a::JSR, 6 }, { "AND", &a::IZX, &a::AND, 6 }, { "???", &a::IMP, &a::XXX, 2 }, { "???", &a::IMP, &a::XXX, 8 }, { "BIT", &a::ZP0, &a::BIT, 3 }, { "AND", &a::ZP0, &a::AND, 3 }, { "ROL", &a::ZP0, &a::ROL, 5 }, { "???", &a::IMP, &a::XXX, 5 }, { "PLP", &a::IMP, &a::PLP, 4 }, { "AND", &a::IMM, &a::AND, 2 }, { "ROL", &a::IMP, &a::ROL, 2 }, { "???", &a::IMP, &a::XXX, 2 }, { "BIT", &a::ABS, &a::BIT, 4 }, { "AND", &a::ABS, &a::AND, 4 }, { "ROL", &a::ABS, &a::ROL, 6 }, { "???", &a::IMP, &a::XXX, 6 },
        { "BMI", &a::REL, &a::BMI, 2 }, { "AND", &a::IZY, &a::AND, 5 }, { "???", &a::IMP, &a::XXX, 2 }, { "???", &a::IMP, &a::XXX, 8 }, { "???", &a::IMP, &a::NOP, 4 }, { "AND", &a::ZPX, &a::AND, 4 }, { "ROL", &a::ZPX, &a::ROL, 6 }, { "???", &a::IMP, &a::XXX, 6 }, { "SEC", &a::IMP, &a::SEC, 2 }, { "AND", &a::ABY, &a::AND, 4 }, { "???", &a::IMP, &a::NOP, 2 }, { "???", &a::IMP, &a::XXX, 7 }, { "???", &a::IMP, &a::NOP, 4 }, { "AND", &a::ABX, &a::AND, 4 }, { "ROL", &a::ABX, &a::ROL, 7 }, { "???", &a::IMP, &a::XXX, 7 },
        { "RTI", &a::IMP, &a::RTI, 6 }, { "EOR", &a::IZX, &a::EOR, 6 }, { "???", &a::IMP, &a::XXX, 2 }, { "???", &a::IMP, &a::XXX, 8 }, { "???", &a::IMP, &a::NOP, 3 }, { "EOR", &a::ZP0, &a::EOR, 3 }, { "LSR", &a::ZP0, &a::LSR, 5 }, { "???", &a::IMP, &a::XXX, 5 }, { "PHA", &a::IMP, &a::PHA, 3 }, { "EOR", &a::IMM, &a::EOR, 2 }, { "LSR", &a::IMP, &a::LSR, 2 }, { "???", &a::IMP, &a::XXX, 2 }, { "JMP", &a::ABS, &a::JMP, 3 }, {"EOR", &a::ABS, &a::EOR, 4 }, { "LSR", &a::ABS, &a::LSR, 6 }, { "???", &a::IMP, &a::XXX, 6 },
        { "BVC", &a::REL, &a::BVC, 2 }, { "EOR", &a::IZY, &a::EOR, 5 }, { "???", &a::IMP, &a::XXX, 2 }, { "???", &a::IMP, &a::XXX, 8 }, { "???", &a::IMP, &a::NOP, 4 }, { "EOR", &a::ZPX, &a::EOR, 4 }, { "LSR", &a::ZPX, &a::LSR, 6 }, { "???", &a::IMP, &a::XXX, 6 }, { "CLI", &a::IMP, &a::CLI, 2 }, { "EOR", &a::ABY, &a::EOR, 4 }, { "???", &a::IMP, &a::NOP, 2 }, { "???", &a::IMP, &a::XXX, 7 }, { "???", &a::IMP, &a::NOP, 4 }, { "EOR", &a::ABX, &a::EOR, 4 }, { "LSR", &a::ABX, &a::LSR, 7 }, { "???", &a::IMP, &a::XXX, 7 },
        { "RTS", &a::IMP, &a::RTS, 6 }, { "ADC", &a::IZX, &a::ADC, 6 }, { "???", &a::IMP, &a::XXX, 2 }, { "???", &a::IMP, &a::XXX, 8 }, { "???", &a::IMP, &a::NOP, 3 }, { "ADC", &a::ZP0, &a::ADC, 3 }, { "ROR", &a::ZP0, &a::ROR, 5 }, { "???", &a::IMP, &a::XXX, 5 }, { "PLA", &a::IMP, &a::PLA, 4 }, { "ADC", &a::IMM, &a::ADC, 2 }, { "ROR", &a::IMP, &a::ROR, 2 }, { "???", &a::IMP, &a::XXX, 2 }, { "JMP", &a::IND, &a::JMP, 5 }, { "ADC", &a::ABS, &a::ADC, 4 }, { "ROR", &a::ABS, &a::ROR, 6 }, { "???", &a::IMP, &a::XXX, 6 },
        { "BVS", &a::REL, &a::BVS, 2 }, { "ADC", &a::IZY, &a::ADC, 5 }, { "???", &a::IMP, &a::XXX, 2 }, { "???", &a::IMP, &a::XXX, 8 }, { "???", &a::IMP, &a::NOP, 4 }, { "ADC", &a::ZPX, &a::ADC, 4 }, { "ROR", &a::ZPX, &a::ROR, 6 }, { "???", &a::IMP, &a::XXX, 6 }, { "SEI", &a::IMP, &a::SEI, 2 }, { "ADC", &a::ABY, &a::ADC, 4 }, { "???", &a::IMP, &a::NOP, 2 }, { "???", &a::IMP, &a::XXX, 7 }, { "???", &a::IMP, &a::NOP, 4 }, { "ADC", &a::ABX, &a::ADC, 4 }, { "ROR", &a::ABX, &a::ROR, 7 }, { "???", &a::IMP, &a::XXX, 7 },
        { "???", &a::IMP, &a::NOP, 2 }, { "STA", &a::IZX, &a::STA, 6 }, { "???", &a::IMP, &a::NOP, 2 }, { "???", &a::IMP, &a::XXX, 6 }, { "STY", &a::ZP0, &a::STY, 3 }, { "STA", &a::ZP0, &a::STA, 3 }, { "STX", &a::ZP0, &a::STX, 3 }, { "???", &a::IMP, &a::XXX, 3 }, { "DEY", &a::IMP, &a::DEY, 2 }, { "???", &a::IMP, &a::NOP, 2 }, { "TXA", &a::IMP, &a::TXA, 2 }, { "???", &a::IMP, &a::XXX, 2 }, { "STY", &a::ABS, &a::STY, 4 }, { "STA", &a::ABS, &a::STA, 4 }, { "STX", &a::ABS, &a::STX, 4 }, { "???", &a::IMP, &a::XXX, 4 },

    };

}

CPU6502::~CPU6502() {

}

uint8_t CPU6502::Read(uint16_t add) {
    return bus->Read(add, false);
}

void CPU6502::Write(uint16_t add, uint8_t data) {
    bus->Write(add, data);
}
