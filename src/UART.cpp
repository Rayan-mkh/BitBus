#include<iostream>
#include <cstdint>
#include "../include/device.hpp"
#include "../include/bus.hpp"
#include"../include/UART.hpp"

void UART::send(uint8_t data){
    if(state_ == Sending || state_ == Receiving){
        std::cout << "This device is busy" << std::endl;
    } else {
        current_Byte = data;
        state_ = Sending;

        busPtr_->transmit(this, data);

        state_ = Pending;
    }
}
void UART::receive(uint8_t data){
    if(state_ == Sending || state_ == Receiving){
        std::cout << "This device is busy" << std::endl;
    } else {
        current_Byte = data;
        state_ = Receiving;

        std::cout << "[" << name_ << "] Received byte: 0x" << std::hex << (int)data << std::endl;

        state_ = Pending;
    }
}

void UART::update(){
    if(state_ != Sending){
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
        state_ = Pending;
    }
}