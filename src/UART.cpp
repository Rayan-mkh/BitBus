#include<iostream>
#include <cstdint>
#include <string.h>
#include <bitset>
#include<vector>
#include <fstream>
#include "../include/device.hpp"
#include "../include/bus.hpp"
#include"../include/UART.hpp"

std::ofstream UART::vcdFile_;
int UART::vcdTime_ = 0;
std::vector<UART*> UART::instances_;

UART::UART(std::string name, int id, int baudRate, int dataBits, Parity parity, int stopBits)
    : Device(name, id), baud_Rate(baudRate), data_Bits(dataBits), prt(parity), stop_Bits(stopBits) {
            std::cout << "[" << name_ << "] Configured: baud=" << baud_Rate 
              << ", data_bits=" << data_Bits 
              << ", parity=NONE" 
              << ", stop_bits=" << stop_Bits << std::endl;

                  instances_.push_back(this);
                  std::cout << "..." << std::endl;
    }

    std::bitset<8> UART::Cbits(char c) {
    return std::bitset<8>(c);
}

void UART::send(uint8_t data){
    if(st_ == Sending || st_ == Receiving){
        std::cout << "This device is busy" << std::endl;
    } else {
        current_Byte = data;
        st_ = Sending;

        bool startBit = 0;
        bool stopBit = 1;

        std::cout << "[" << name_ << " | ID:" << id_ << "]  Frame Sent -> " 
                  << startBit << " | " << Cbits(data) << " | " << stopBit << std::endl;


                  logFrameToVCD(data);
        busPtr_->transmit(this, data);
        
        st_ = Pending;
    }
}

void UART::receive(uint8_t data){
    if(st_ == Sending || st_ == Receiving){
        std::cout << "This device is busy" << std::endl;
    } else {
        current_Byte = data;
        st_ = Receiving;

        bool startBit = 0;
        bool stopBit = 1;

        std::cout << "[" << name_ << "] Frame received -> " 
                  << startBit << " | " << Cbits(data) << " | " << stopBit << std::endl;

        std::cout << "[" << name_ << " | ID:" << id_ << "] Decoded byte: 0x" 
                  << std::hex << (int)data << std::dec 
                  << " ('" << (char)data << "')" << std::endl;
        logFrameToVCD(data);
        st_ = Pending;
    }
}

void UART::update(){
    if(st_ != Sending){
        return;
    }
    
    uint8_t bitToSend;

    if(bit_Index == 0){
        bitToSend = 0; 
    } else if(bit_Index <= data_Bits){
        bitToSend = (current_Byte >> (bit_Index- 1)) & 1; 
    } else {
        bitToSend = 1; 
    }

    busPtr_->transmit(this, bitToSend);
    bit_Index++;

    if(bit_Index > data_Bits + 1){
        bit_Index = 0;
        st_ = Pending;
    }
}



void UART::sendMsg(std::string msg) {
    for(size_t j = 0; j < msg.size(); j++){
        send(static_cast<uint8_t>(msg[j]));
    }

}


std::vector<uint8_t> UART::getFrameBits(uint8_t data) const {
    std::vector<uint8_t> bits;
    bits.push_back(0);

    for(int i = data_Bits - 1; i >= 0; i--){
        bits.push_back((data >> i) & 1); 
    }

    bits.push_back(1);
    return bits;
}

void UART::initVCD(const std::string& filename){
    vcdFile_.open(filename);
    vcdFile_ << "$timescale 1us $end\n";
    vcdFile_ << "$scope module BitBus $end\n";
    for(UART* u : instances_){
        vcdFile_ << "$var wire 1 s" << u->id_ << " " << u->name_ << " $end\n";
        vcdFile_ << "$var wire 8 d" << u->id_ << " " << u->name_ << "_data $end\n";
    }
    vcdFile_ << "$upscope $end\n$enddefinitions $end\n#0\n";
    
}


void UART::logFrameToVCD(uint8_t data){
    if(!vcdFile_.is_open()) return;
    for(uint8_t bit : getFrameBits(data)){
        vcdTime_ +=(1.0 / baud_Rate) * 1e6;
        vcdFile_ << "#" << vcdTime_ << "\n" << (int)bit << "s" << id_ << "\n";
        vcdFile_ << "b" << std::bitset<8>(data) << " d" << id_ << "\n";
    }
}
void UART::closeVCD(){
    if(vcdFile_.is_open()) vcdFile_.close();
}