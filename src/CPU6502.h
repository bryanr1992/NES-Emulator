#pragma once
#include<cstdint>
#include<string>
#include <vector>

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

    // Following functions are meant to emulate the addressing mode Acc mode is default
    // https://www.masswerk.at/6502/6502_instruction_set.html
    uint8_t IMP();  uint8_t IMM();
    uint8_t ZP0();  uint8_t ZPX();
    uint8_t ZPY();  uint8_t REL();
    uint8_t ABS();  uint8_t ABX();
    uint8_t ABY();  uint8_t IND();
    uint8_t IZX();  uint8_t IZY();

    //TODO: 56 OPCODES
    //
    //Assumption: Every OPCODE returns an 8 bit value since every register except PC is 8 bit.
    uint8_t ADC(); uint8_t AND(); uint8_t ASL(); uint8_t BCC();
    uint8_t BCS(); uint8_t BEQ(); uint8_t BIT(); uint8_t BMI();
    uint8_t BNE(); uint8_t BPL(); uint8_t BRK(); uint8_t BVC();
    uint8_t BVS(); uint8_t CLC(); uint8_t CLD(); uint8_t CLI();
    uint8_t CLV(); uint8_t CMP(); uint8_t CPX(); uint8_t CPY();
    uint8_t DEC(); uint8_t DEX(); uint8_t DEY(); uint8_t EOR(); 
    uint8_t INC(); uint8_t INX(); uint8_t INY(); uint8_t JMP(); 
    uint8_t JSR(); uint8_t LDA(); uint8_t LDX(); uint8_t LDY(); 
    uint8_t LSR(); uint8_t NOP(); uint8_t ORA(); uint8_t PHA(); 
    uint8_t PHP(); uint8_t PLA(); uint8_t PLP(); uint8_t ROL(); 
    uint8_t ROR(); uint8_t RTI(); uint8_t RTS(); uint8_t SBC(); 
    uint8_t SEC(); uint8_t SED(); uint8_t SEI(); uint8_t STA(); 
    uint8_t STX(); uint8_t STY(); uint8_t TAX(); uint8_t TAY(); 
    uint8_t TSX(); uint8_t TXA(); uint8_t TXS(); uint8_t TYA();

    uint8_t XXX(); //illegal OPCODES

    //SIGNALS
    void clock();

    /*
     * All 3 of the following signals can occur at any given time.
     * They must behave asynchronously.
     * They interrupt the processor from doing what it is currently doing.
     * However, the processor will finish the instruction that is currently
     * executing.
     *
     * Depending on the type of interrupt, various things in the procesor change.
     * */
    void reset();
    void irq(); // Interrupt request sigal. CAN BE IGNORED DEPENDING ON FLAGS
    void nmi(); // non maskable interrupt request signal. CAN NEVER BE IGNORED
    
    // NECESSARY FOR OUR FETCH, DECODE, EXECUTE CYCLE

    uint8_t fetch();
    uint8_t fetched = 0x00;

    uint16_t addr_abs = 0x0000;
    uint16_t relative_addr = 0x0000;
    uint8_t opcode = 0x00;
    uint8_t cycles = 0;

private:
    Bus *bus = nullptr;

private:
    void Write(uint16_t add, uint8_t data);
    uint8_t Read(uint16_t add);

    //TODO: add a Setter and Getter for the FLAGS
    //This would be used to set the bits in the status
    //register depending on which flag we are interested on

    struct INSTRUCTION {
        std::string name; //mnemonic
        uint8_t(CPU6502::*addrmode)(void) = nullptr;
        uint8_t(CPU6502::*operation)(void) = nullptr;
        uint8_t cycles = 0;
    };

    std::vector<INSTRUCTION> lookup;
};
