# Multi-Threaded TCP Load Balancer (C++17)

A high-performance, multi-threaded Layer 4 (TCP) Load Balancer built in C++. It distributes incoming traffic across multiple backend servers using a **Round-Robin** algorithm.

Designed with a focus on concurrency, modularity, and modern C++ practices suitable for high-throughput environments.

## 🚀 Key Features

*   **Concurrency:** Uses `std::thread` to handle multiple clients simultaneously without blocking.
*   **Lock-Free Logic:** Uses `std::atomic<size_t>` for the Round-Robin counter, avoiding expensive mutex locks in the critical path.
*   **Modular Design:** Separation of concern between connection handling, load balancing logic, and backend management.
*   **Zero External Dependencies:** Built using only the C++ Standard Library and POSIX sockets.

## 🛠️ Tech Stack

*   **Language:** C++17
*   **Build System:** GNU Make
*   **Networking:** BSD Sockets (sys/socket.h)
*   **OS:** Linux / WSL / macOS

## 📂 Project Structure

```
.
├── src/
│   ├── main.cpp           # Entry point
│   ├── LoadBalancer.h     # Class definition & Interface
│   └── LoadBalancer.cpp   # Core logic (Threading, Relaying)
├── Makefile               # Compilation rules
└── README.md
```

## ⚡ Building and Running

1.  **Build the project:**
    ```bash
    make
    ```

2.  **Run the Load Balancer:**
    ```bash
    ./load_balancer
    ```
    *Listening on port 8080...*

## 🧪 Testing

To test the load balancer, you need to simulate backend servers. You can use `netcat` (nc) for this.

**1. Start Backend Servers (in separate terminals):**

*Backend 1 (Port 9001):*
```bash
while true; do echo -e "HTTP/1.1 200 OK\r\nContent-Length: 12\r\n\r\nServer 9001" | nc -l -p 9001; done
```

*Backend 2 (Port 9002):*
```bash
while true; do echo -e "HTTP/1.1 200 OK\r\nContent-Length: 12\r\n\r\nServer 9002" | nc -l -p 9002; done
```

**2. Send Requests:**

In a new terminal:
```bash
curl http://localhost:8080
```

**3. Expected Output:**
You should see the responses alternate between **Server 9001** and **Server 9002**.

## 🔮 Future Improvements
*   Implement a Thread Pool to reduce the overhead of creating a thread per request.
*   Add Active Health Checks (Heartbeats) to remove dead backends from the rotation.
*   Implement Weighted Round-Robin.

## 📄 License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
