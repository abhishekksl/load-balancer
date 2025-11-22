#include <bits/stdc++.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

struct Backend {
    string host;
    int port;
};

string read_request(int client) {
    char buffer[4096];
    int bytes = recv(client, buffer, sizeof(buffer), 0);
    if (bytes <= 0) return {};
    return string(buffer, bytes);
}

bool forward_request(const Backend& backend, const string& req) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return false;

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(backend.port);
    if (inet_pton(AF_INET, backend.host.c_str(), &addr.sin_addr) <= 0) {
        close(sock);
        return false;
    }

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return false;
    }

    send(sock, req.c_str(), req.size(), 0);

    char buffer[4096];
    recv(sock, buffer, sizeof(buffer), 0); // ignore response for v1

    close(sock);
    return true;
}

int main() {
    vector<Backend> backends = {
        {"127.0.0.1", 9001},
        {"127.0.0.1", 9002},
        {"127.0.0.1", 9003}
    };

    int serverSock = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSock < 0) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(serverSock);
        return 1;
    }

    if (listen(serverSock, 128) < 0) {
        perror("listen");
        close(serverSock);
        return 1;
    }

    cout << "Load balancer listening on port 8080\n";

    int next = 0;
    while (true) {
        int client = accept(serverSock, nullptr, nullptr);
        if (client < 0) {
            perror("accept");
            continue;
        }

        string req = read_request(client);
        if (req.empty()) {
            close(client);
            continue;
        }

        const Backend& b = backends[next];
        bool ok = forward_request(b, req);

        cout << (ok ? "[OK]" : "[FAIL]")
             << " backend " << b.host << ":" << b.port << "\n";

        next = (next + 1) % backends.size();
        close(client);
    }

    close(serverSock);
    return 0;
}
