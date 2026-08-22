#include<iostream>
#include<fstream>
#include<vector>
#include"../include/bus.hpp"
#include "../include/device.hpp"
#include "../include/UART.hpp"

int main(){

Bus NewBus;

    UART deviceA("UART_TX", 1);
    
    UART deviceB("UART_RX", 2);

    
    

    deviceA.attachToBus(&NewBus);
    
    deviceB.attachToBus(&NewBus);

    
    
    
 
    std::cout<<"\nThe total number of devices is: "<<NewBus.getDeviceCount()<<"\n"<<std::endl;
    UART::initVCD("sim.vcd");
     
    //send whatever you want here 
     deviceA.sendMsg("RAYAN");  

     UART::closeVCD();


    
    

    return 0;
}