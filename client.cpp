#include "common.h"
#include<iostream>
#include<thread>

int client_socket;

void receive_message() {
    char buffer[BUFFER_SIZE];
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);

        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE-1, 0);
        if(bytes_received <= 0){
            std::cout << "Disconnected from server" << std::endl;
            exit(0);
        }

        std::cout << "\r" << std::string(buffer, bytes_received).c_str() << std::endl;
        fflush(stdout);
    }
    
}

int main() {
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(client_socket < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    sockaddr_in server_address{};
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);

    if(inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr) <= 0) {
        perror("Invalid address");
        exit(EXIT_FAILURE);
    }

    if (connect(client_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    std::string username;
    std::cout << "Enter your username: ";
    std::getline(std::cin, username);
    send(client_socket, username.c_str(), username.size(), 0);

    std::cout << "Connected! Start typing message (Ctrl+c to quit)" << std::endl;

    std::thread receiver(receive_message);
    receiver.detach();

    std::string message;
    while(std::getline(std::cin, message)) {
        send(client_socket, message.c_str(), message.size(), 0);
    }

    close(client_socket);

    return 0;
}