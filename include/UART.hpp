#pragma once
#include "./device.hpp"
#include <cstdint>
#include <string>
#include<bitset>
#include<fstream>
#include<vector>

class UART : public Device {
public:
    enum Parity { None, Even, Odd };

    UART(std::string name, int id, int baud_Rate = 200000,
         int data_Bits = 8, Parity prt = None, int stop_Bits = 1);

    void send(uint8_t data) override;
    void receive(uint8_t data) override;
    void update() override;
    void sendMsg(std::string msg);
    std::bitset<8> Cbits(char c);
     

         static void initVCD(const std::string& filename);
          static void closeVCD();
          std::vector<uint8_t> getFrameBits(uint8_t data) const;

private:
    int baud_Rate;
    int data_Bits;
    Parity prt;
    int stop_Bits;
    std::string PndMessage;
    size_t chr_indx;

    uint8_t current_Byte;
    int bit_Index;
    bool transmitting;

    static std::ofstream vcdFile_;
    static int vcdTime_;
    static std::vector<UART*> instances_;

    void logFrameToVCD(uint8_t data);
};