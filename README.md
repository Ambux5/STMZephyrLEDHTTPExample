# STM32H723 LED Control HTTP Server

Simple HTTP server application for the NUCLEO-H723ZG board that controls an onboard LED via HTTP requests.

## Features

- HTTP server running on port 80
- LED control via web interface
- Ethernet connectivity with DHCP
- Responsive HTML interface

## Hardware Requirements

- NUCLEO-H723ZG development board
- Ethernet connection
- USB connection for flashing and serial output

## Building

```bash
west build -t pristine
west build -b nucleo_h723zg
west flash
```

## Usage

1. Connect the board to Ethernet
2. Monitor serial output to get the assigned IP address (DHCP)
3. Open a browser and navigate to `http://<BOARD_IP>`
4. Use the web interface to control the LED

### API Endpoints

- **GET /on** - Turn LED ON
- **GET /off** - Turn LED OFF
- **GET /** - Display web interface

Example with curl:
```bash
curl http://<BOARD_IP>/on
curl http://<BOARD_IP>/off
```

## Serial Monitor

To see the board's output and find its IP address:
```bash
minicom -D /dev/ttyACM0 -b 115200
```

## Configuration

Network settings in `prj.conf`:
- IPv4 enabled
- DHCP enabled
- Ethernet with STM32 HAL
- TCP sockets enabled

## Project Structure

```
.
├── src/
│   └── main.c          # HTTP server and LED control
├── CMakeLists.txt      # Build configuration
├── prj.conf            # Zephyr configuration
└── README.md           # This file
```
