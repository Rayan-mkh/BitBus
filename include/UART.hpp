#pragma once
#include "./device.hpp"
#include <cstdint>

class UART : public Device {
public:
    enum Parity { None, Even, Odd };

    UART(std::string name, int id, int baud_Rate = 9600,
         int data_Bits = 8, Parity prt = None, int stop_Bits = 1);

    void send(uint8_t data) override;
    void receive(uint8_t data) override;
    void update() override;

private:
    int baud_Rate;
    int data_Bits;
    Parity prt;
    int stop_Bits;

    uint8_t current_Byte;
    int bit_Index;
    bool transmitting;
};