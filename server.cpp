#include "common.h"
#include "message_logger.h"
#include<iostream>
#include<unordered_map>
#include<vector>
#include<thread>
#include<mutex>
#include<ctime>
#include<csignal>
#include<algorithm>

struct Client {
    int socket_fd;
    std::string username;
    time_t joined_at;
};
std::unordered_map<int, Client> clients;
std::vector<Message> messages;
std::mutex clients_mutex;

void broadcast_message(const std::string &message, int sender_fd) {
    time_t now = time(nullptr);
    std::string full_message = message + "[" + format_time(now) + "]\n";

    Message msg;
    msg.text = message;
    msg.sender_fd = sender_fd;
    msg.send_at = now;

    std::lock_guard<std::mutex> lock(clients_mutex);
    for(const auto &[fd, client]: clients) {
        if(fd != sender_fd) {
            send(fd, full_message.c_str(), full_message.size(), 0);
        }
    }

    std::cout << full_message;
    messages.push_back(msg);
}

void remove_client(int socket_fd) {
    std::lock_guard<std::mutex> lock(clients_mutex);
    clients.erase(socket_fd);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];

    memset(buffer, 0, BUFFER_SIZE);
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE-1, 0);

    if(bytes_received <= 0) {
        close(client_socket);
        return;
    }

    std::string username(buffer, bytes_received);

    {
        std::lock_guard<std::mutex> lock(clients_mutex);
        clients[client_socket] = {client_socket, username};
    }

    std::string join_msg = "\n" + username + " has joined the chat.";
    broadcast_message(join_msg, client_socket);

    while (true) {
        bytes_received = recv(client_socket, buffer, BUFFER_SIZE-1, 0);

        if(bytes_received <= 0) break;

        std::string message = username + ": " + std::string(buffer, bytes_received) ;

        broadcast_message(message, client_socket);
    }

    std::string leave_msg = "\n" + username + " has left the chat.";
    remove_client(client_socket);
    broadcast_message(leave_msg, client_socket);
    close(client_socket);
}

void handle_shutdown(int signum) {
    std::cout << "\nServer shutting down. Saving messages....\n";
    save_messages_to_file(messages, "chat_log.txt");
    exit(0);
}

int main() {

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    signal(SIGINT, handle_shutdown);

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;

    address.sin_port = htons(PORT);

    if(bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if(listen(server_fd, 10) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    std::cout << "Server listening on port: " << PORT << std::endl;

    while(true) {
        sockaddr_in client_address{};
        socklen_t client_len = sizeof(client_address);

        int client_socket = accept(server_fd, (struct sockaddr*)&client_address, &client_len);

        if(client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        std::thread(handle_client, client_socket).detach();
    }
    
    close(server_fd);

    return 0;
}