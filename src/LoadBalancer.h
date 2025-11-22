#pragma once

#include <string>
#include <vector>
#include <atomic>
#include <mutex>

struct Backend {
    std::string host;
    int port;
};

class LoadBalancer {
public:
    LoadBalancer(int port, std::vector<Backend> backends);
    ~LoadBalancer();

    // Starts the load balancer
    void run();

private:
    int server_socket_fd;
    int port;
    std::vector<Backend> backends;
    
    // Atomic counter for Round Robin selection
    std::atomic<size_t> current_backend_index;

    // Helper functions
    void handle_client(int client_socket_fd);
    int connect_to_backend(const Backend& backend);
    Backend get_next_backend();
    void relay_data(int source_fd, int dest_fd);
};
