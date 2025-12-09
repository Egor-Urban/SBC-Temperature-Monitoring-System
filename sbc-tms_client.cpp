//sbc-tms_client.cpp



#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>
#include <ctime>
#include <sys/stat.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>



std::string get_current_time() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* tm_info = std::localtime(&now_time);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    return std::string(buffer);
}


std::string get_log_filename() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* tm_info = std::localtime(&now_time);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "logs/%Y-%m-%d.log", tm_info);
    return std::string(buffer);
}



void log_message(const std::string& msg) {
    struct stat st;
    if (stat("logs", &st) != 0) {
        mkdir("logs", 0777);
    }

    std::ofstream log(get_log_filename(), std::ios::app);
    log << msg << std::endl;
}


void print_help() {
    std::cout << "Usage: program [-h] [-ip <IP>] [-port <PORT>]\n";
    std::cout << "Options:\n";
    std::cout << "  -h        Show this help message\n";
    std::cout << "  -ip       Specify server IP address\n";
    std::cout << "  -port     Specify server port\n";
}



int main(int argc, char* argv[]) {
    std::cout << "Single-Board Computer Temperature Monitoring System" << std::endl;
    std::cout << "By Urban Egor" << std::endl;
    std::cout << "" << std::endl;

    // std
    std::string default_ip = "192.168.1.20";
    int default_port = 12345;

    std::string input_ip;
    int server_port = 0;

    // args -h -ip -port
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-h") == 0) {
            print_help();
            return 0;
        } else if (strcmp(argv[i], "-ip") == 0 && i + 1 < argc) {
            input_ip = argv[i + 1];
            i++;
        } else if (strcmp(argv[i], "-port") == 0 && i + 1 < argc) {
            server_port = std::stoi(argv[i + 1]);
            i++;
        } else {
            std::cout << "Unknown argument: " << argv[i] << std::endl;
            print_help();
            return 1;
        }
    }

    if (input_ip.empty()) {
        std::cout << "[>] IP [" << default_ip << "]: ";
        std::getline(std::cin, input_ip);
        if (input_ip.empty()) input_ip = default_ip;
    }

    if (server_port == 0) {
        std::string input_port_str;
        std::cout << "[>] PORT [" << default_port << "]: ";
        std::getline(std::cin, input_port_str);
        if (input_port_str.empty()) server_port = default_port;
        else server_port = std::stoi(input_port_str);
    }

    std::cout << "Themperature monitor log (in celsius):" << std::endl;

    while (true) {
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) { perror("socket"); return 1; }

        sockaddr_in server_addr{};
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(server_port);
        inet_pton(AF_INET, input_ip.c_str(), &server_addr.sin_addr);

        if (connect(sock, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect");
            close(sock);
            sleep(60); 
            continue;
        }

        char buffer[1024];
        int bytes = recv(sock, buffer, sizeof(buffer)-1, 0);
        if (bytes > 0) {
            buffer[bytes] = '\0';

            std::string temp_str(buffer);
            std::string current_time = get_current_time();

            size_t pos = 0;
            while ((pos = temp_str.find('\n')) != std::string::npos) {
                std::string line = temp_str.substr(0, pos);
                temp_str.erase(0, pos + 1);
                size_t idx = line.find("/temp: ");
                if (idx != std::string::npos) {
                    std::string zone = line.substr(21, line.find("/temp") - 21);
                    std::string temp = line.substr(idx + 7);
                    std::string formatted = "[" + current_time + "][" + zone + "] " + temp;
                    std::cout << formatted << std::endl;
                    log_message(formatted);
                }
            }
        }

        close(sock);
        sleep(30);
    }

    return 0;
}
