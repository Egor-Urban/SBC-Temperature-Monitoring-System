// sbv-tms_server.cpp



#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <cstring>
#include <netinet/in.h>
#include <unistd.h>
#include <cstdlib> 



std::string getTemperatures() {
    std::ostringstream temps;
    for (const auto &zone : std::vector<std::string>{
        "/sys/class/thermal/thermal_zone0/temp",
        "/sys/class/thermal/thermal_zone1/temp"
    }) {
        std::ifstream file(zone);
        if (file) {
            int temp;
            file >> temp;
            temps << zone << ": " << temp / 1000.0 << "°C\n";
        }
    }
    return temps.str();
}



int main(int argc, char* argv[]) {
    int port = 12345;  // std port

    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "-port" && i + 1 < argc) {
            port = std::atoi(argv[i + 1]);
            ++i; 
        }
    }

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port); 
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }

    if (listen(server_fd, 1) < 0) {
        perror("listen");
        return 1;
    }

    std::cout << "SBC-TMS Server listening on port " << port << "\n";

    while (true) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        std::string data = getTemperatures();
        send(client_fd, data.c_str(), data.size(), 0);
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
