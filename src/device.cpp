#include "../include/device.hpp"
#include "../include/bus.hpp"

Device::Device(std::string name, int id, Bus* busPtr, Status st)
    : name_(name), id_(id), busPtr_(busPtr), st_(st) {}

Device::~Device() {}

void Device::attachToBus(Bus* bus){
    busPtr_ = bus;
    bus->addDevice(this);
}

int Device::getId() const {
    return id_;
}

std::string Device::getName() const {
    return name_;
}

Device::Status Device::getState() const {
    return st_;
}

void Device::setState(Status newState){
    st_ = newState;
}