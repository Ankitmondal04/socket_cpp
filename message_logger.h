#ifndef MESSAGE_LOGGER
#define MESSAGE_LOGGER

#include<string>
#include<vector>
#include<ctime>

struct Message{
    std::string text;
    int sender_fd;
    time_t send_at;
};

std::string format_time(time_t t);
void save_messages_to_file(const std::vector<Message> &messages, const std::string &filename);

#endif