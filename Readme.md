# BitBus

A C++ simulator for communication protocols.

BitBus is designed to model how devices exchange data over a shared bus across different communication protocols. The first protocol implemented is UART, simulating device framing (start bit, data bits, stop bit), byte-level sending/receiving between devices, and console logging of each transmission. The project also generates a `.vcd` waveform file so the actual bit-level signal can be visualized in tools like GTKWave or PulseView.

The architecture separates generic device/bus behavior from protocol-specific logic, so additional protocols (e.g. SPI, I2C) can be added later without changing the core `Device`/`Bus` design.

## Status

This project is a work in progress. Currently implemented: UART. 