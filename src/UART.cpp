#include<iostream>
#include <cstdint>
#include <string.h>
#include <bitset>
#include "../include/device.hpp"
#include "../include/bus.hpp"
#include"../include/UART.hpp"

UART::UART(std::string name, int id, int baudRate, int dataBits, Parity parity, int stopBits)
    : Device(name, id), baud_Rate(baudRate), data_Bits(dataBits), prt(parity), stop_Bits(stopBits) {
            std::cout << "[" << name_ << "] Configured: baud=" << baud_Rate 
              << ", data_bits=" << data_Bits 
              << ", parity=NONE" 
              << ", stop_bits=" << stop_Bits << std::endl;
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