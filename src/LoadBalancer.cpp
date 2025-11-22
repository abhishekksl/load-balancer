#include "LoadBalancer.h"
#include <iostream>
#include <thread>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>

// Constructor
LoadBalancer::LoadBalancer(int port, std::vector<Backend> backends)
    : port(port), backends(std::move(backends)), current_backend_index(0) {
    
    server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    setsockopt(server_socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(server_socket_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket_fd, 10) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    std::cout << "Load Balancer running on port " << port << std::endl;
}

// Destructor
LoadBalancer::~LoadBalancer() {
    close(server_socket_fd);
}

// Round-Robin Selection
Backend LoadBalancer::get_next_backend() {
    // Atomic fetch_add ensures thread safety
    size_t idx = current_backend_index.fetch_add(1) % backends.size();
    return backends[idx];
}

void LoadBalancer::run() {
    while (true) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_socket_fd, (sockaddr*)&client_addr, &client_len);

        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }

        // Spawn a new thread to handle this client independently
        std::thread(&LoadBalancer::handle_client, this, client_fd).detach();
    }
}

int LoadBalancer::connect_to_backend(const Backend& backend) {
    int backend_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (backend_fd < 0) return -1;

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(backend.port);
    if (inet_pton(AF_INET, backend.host.c_str(), &addr.sin_addr) <= 0) {
        close(backend_fd);
        return -1;
    }

    if (connect(backend_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        close(backend_fd);
        return -1;
    }

    return backend_fd;
}

void LoadBalancer::handle_client(int client_fd) {
    Backend backend = get_next_backend();
    int backend_fd = connect_to_backend(backend);

    if (backend_fd < 0) {
        std::cerr << "[Error] Could not connect to backend " << backend.host << ":" << backend.port << std::endl;
        close(client_fd);
        return;
    }

    std::cout << "[Log] Forwarding client to " << backend.host << ":" << backend.port << std::endl;

    // Read request from client
    char buffer[4096];
    ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer), 0);
    
    if (bytes_read > 0) {
        // Send to backend
        send(backend_fd, buffer, bytes_read, 0);

        // Receive response from backend
        ssize_t bytes_received = recv(backend_fd, buffer, sizeof(buffer), 0);
        if (bytes_received > 0) {
            // Send response back to client
            send(client_fd, buffer, bytes_received, 0);
        }
    }

    // Cleanup
    close(client_fd);
    close(backend_fd);
}
