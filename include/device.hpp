#pragma once
#include <string>
#include <cstdint>
class Bus;

class Device {
public:
    enum Status {
        Pending,
        Sending,
        Receiving,
        Error
    };

    Device(std::string name, int id, Bus* busPtr = nullptr, Status st = Pending);
    virtual ~Device();

    virtual void send(uint8_t data) = 0;
    virtual void receive(uint8_t data) = 0;
    virtual void update() = 0;

    int getId() const;
    std::string getName() const;
    Status getState() const;
    void attachToBus(Bus* bus);

protected:
    void setState(Status newState);

    std::string name_;
    int id_;
    Bus* busPtr_;
    Status st_;
};