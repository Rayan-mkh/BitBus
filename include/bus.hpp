#pragma once
#include <vector>

class Device; 

class Bus {
public:
    Bus();
    ~Bus();
 
    void addDevice(Device* dev);
    void removeDevice(Device* dev);
    int  getDeviceCount() const;

    void transmit(Device* sender,u_int8_t data);
    void update();

private:
    std::vector<Device*> devices_;
};