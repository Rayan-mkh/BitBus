#include <iostream>
#include <cstdint>
#include "../include/bus.hpp"
#include "../include/device.hpp"

Bus::Bus() {
    std::cout<<"Bus intialized | 0 device attached\n"<<std::endl;
}
Bus::~Bus() {}


void Bus::addDevice(Device* dev){
    devices_.push_back(dev);
    std::cout << "[Bus] Device {Name:" << dev->getName() << " | ID:" << dev->getId() << "} attached "<<std::endl;
}
void Bus::removeDevice(Device* dev){
    for(int i = 0; i < devices_.size(); i++){
        if(devices_[i] == dev){
            devices_.erase(devices_.begin() + i);
            std::cout << "[Bus] Device removed " << dev->getName() << " | ID:" << dev->getId() << std::endl;
            return;
        }
    }
    std::cout << "[Bus] Device not found." << std::endl;
}
int  Bus::getDeviceCount() const{

return  devices_.size();
}


void Bus::transmit(Device* sender,uint8_t data){
    for(Device* dev : devices_){
        if(dev != sender){
            dev->receive(data);
        }
    }
}