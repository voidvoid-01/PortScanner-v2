# Port Scanner

A simple TCP port scanner written in C. Scans one port, a range of ports,
or all ports (1–65535) on a given IP address.

Built as a learning project to understand sockets, `connect()`, and
command-line arguments (`argc` / `argv`).

## Features

- **Single port** — check if one specific port is open
- **Range** — scan a range of ports (e.g. 1–1024)
- **All ports** — scan the full 1–65535 range
- Uses TCP (`SOCK_STREAM`) via `connect()` — the simplest, most portable scan
- Prints only open ports for range/all modes

## Build

```bash
gcc portscan.c -o portscan

## Run 
./portscan <ip>                     # scan ALL ports (1–65535)
./portscan <ip> <port>              # scan ONE port
./portscan <ip> <start> <end>       # scan a RANGE of ports

## Examples 
./portscan 127.0.0.1 8080           # is port 8080 open?
./portscan 127.0.0.1 1 1024         # scan common ports
./portscan 127.0.0.1                # scan everything (slow)