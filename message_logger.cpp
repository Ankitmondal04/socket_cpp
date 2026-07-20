#include"message_logger.h"
#include<fstream>
#include<iostream>

std::string format_time(time_t t) {
    char buf[32];
    strftime(buf, sizeof(buf), "%H:%M:%S, %m/%d/%Y", localtime(&t));
    return std::string(buf);
}

void save_messages_to_file(const std::vector<Message> &messages, const std::string &filename) {
    std::ofstream out(filename);

    if(!out) {
        std::cerr << "Failed to open the file" << std::endl;
        return;
    }

    for(const auto &msg : messages) {
        out << msg.text << "[" << format_time(msg.send_at) << "]\n";
    }

    out.close();
    std::cout << "Saved " << messages.size() << " messages to " << filename << std::endl;
}