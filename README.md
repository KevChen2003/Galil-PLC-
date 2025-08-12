### Galil PLC Control Interface

This project provides a C++ software package for controlling a Galil RIO-47142 Programmable Logic Controller (PLC) via a high-level interface and direct TCP/IP communication. It supports digital and analog input/output operations, device status querying, and raw command execution, compatible with both hardware and simulation environments.

## Overview

The project is divided into two key components:

### 1. High-Level PLC Interface (`Galil` class)

- Object-oriented interface to interact with the Galil PLC’s digital and analog I/O.
- Functions to read sensor inputs, control actuators, and query device status.
- Commands routed through an `EmbeddedFunctions` wrapper to ensure compatibility with simulator and hardware.
- Tested on both a PLC simulator and physical PLC hardware.

### 2. Direct TCP/IP Communication (`EmbeddedFunctions` class)

- Implements TCP socket programming to establish Ethernet communication with the PLC.
- Key functions:
  - `GOpen(address, port)`: Opens a TCP connection to the PLC.
  - `GClose()`: Closes the connection.
  - `GCommand(command)`: Sends a command and receives the PLC’s response.
- Includes error handling for network issues and invalid commands.

## Technologies Used

- C++ (Visual Studio 2022)
- TCP/IP Socket Programming
- Galil RIO-47142 PLC Command Set
- EmbeddedFunctions Interface
- PLC Simulator & Physical Hardware
