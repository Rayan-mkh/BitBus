#pragma once
#include <vector>
#include<cstdint>
#include"./device.hpp"

class Device; 

class Bus {
public:
    Bus();
    ~Bus();
 
    void addDevice(Device* dev);
    void removeDevice(Device* dev);
    int  getDeviceCount() const;

    void transmit(Device* sender,uint8_t data);
    void update();

private:
    std::vector<Device*> devices_;
    

};