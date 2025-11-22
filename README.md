# Simple HTTP Load Balancer (Round-Robin) - C++17

## Overview
A minimal HTTP/TCP load balancer that:
- Listens on port 8080
- Forwards incoming requests to a pool of backend servers
- Uses round-robin selection across backends

## Backends
By default, it forwards to:
- 127.0.0.1:9001
- 127.0.0.1:9002
- 127.0.0.1:9003

## Build
make

## Run
./load_balancer

## Test (in separate terminals)
# Backend 1
while true; do echo -e "HTTP/1.1 200 OK\r\n\r\nServer 1"; nc -l -p 9001; done

# Backend 2
while true; do echo -e "HTTP/1.1 200 OK\r\n\r\nServer 2"; nc -l -p 9002; done

# Backend 3
while true; do echo -e "HTTP/1.1 200 OK\r\n\r\nServer 3"; nc -l -p 9003; done

## Client
curl http://localhost:8080
