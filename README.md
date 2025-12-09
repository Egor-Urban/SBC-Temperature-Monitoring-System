# SBC-TMS (Single-Board Computer Temperature Monitoring System)

**By Urban Egor**

## Overview

SBC-TMS is a lightweight client-server system for monitoring the temperatures of single-board computers (SBCs) remotely.
The server reads temperature values from Linux thermal zones (e.g., `/sys/class/thermal/thermal_zone0/temp`) and sends them over TCP to a client.
The client logs and displays these temperatures in real-time with timestamps.

---

## Features

* Reads temperature data from Linux thermal zones.
* Sends temperature data over TCP from server to client.
* Client logs temperatures into daily log files (`logs/YYYY-MM-DD.log`) and displays them in the terminal.
* Configurable server IP and port via command line or interactive prompt.
* Lightweight and easy to compile on Linux systems.

---

## Requirements

* Linux-based SBC or PC.
* C++17 compatible compiler (tested with `g++`).
* Network connection between client and server machines.

---

## Usage

### Server

1. Compile the server:

```bash
g++ sbv-tms_server.cpp -o sbv-tms_server
```

2. Run the server (default port `12345`):

```bash
./sbv-tms_server
```

3. Optional: specify a custom port:

```bash
./sbv-tms_server -port 5555
```

The server will start listening for client connections and send temperature readings on request.

---

### Client

1. Compile the client:

```bash
g++ sbv-tms_client.cpp -o sbv-tms_client
```

2. Run the client:

```bash
./sbv-tms_client
```

3. You can provide server IP and port as arguments:

```bash
./sbv-tms_client -ip 192.168.1.20 -port 12345
```

4. The client will log temperatures in the `logs` folder and display them in the terminal every 30 seconds.

---

## Example Output

```
[2025-12-09 12:00:00][thermal_zone0] 55.0°C
[2025-12-09 12:00:00][thermal_zone1] 48.0°C
```

Daily logs are saved in the `logs` directory as `YYYY-MM-DD.log`.

---


