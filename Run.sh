#!/bin/bash
# Build the project, run the simulation, then open the waveform in GTKWave

g++ -Iinclude src/main.cpp src/device.cpp src/bus.cpp src/UART.cpp -o tst && ./tst && GTK_PATH= gtkwave sim.vcd