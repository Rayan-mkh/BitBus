#include <iostream>
#include "../include/bus.hpp"
#include "../include/device.hpp"

void Bus::addDevice(Device* dev){
    devices_.push_back(dev);
    std::cout << "[Bus] Device attached." << std::endl;
}
void Bus::removeDevice(Device* dev){
    for(int i = 0; i < devices_.size(); i++){
        if(devices_[i] == dev){
            devices_.erase(devices_.begin() + i);
            std::cout << "[Bus] Device removed." << std::endl;
            return;
        }
    }
    std::cout << "[Bus] Device not found." << std::endl;
}


void Bus::transmit(Device* sender,u_int8_t data){
    for(Device* dev : devices_){
        if(dev != sender){
            dev->receive(data);
        }
    }
}