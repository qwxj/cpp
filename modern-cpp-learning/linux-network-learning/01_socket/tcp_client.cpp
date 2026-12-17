#include<iostream>
#include <cstring>
#include <sys/socket.h>
#include<arpa/inet.h>
#include <unistd.h>
#include "tcp_protocol.h"


int main()
{
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(client_fd == -1)
    {
        perror("socket");
        return -1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if(connect(client_fd, (sockaddr*)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("connect");
        close(client_fd);
        return -1;
    }
    std::cout << "connected to server"<< std::endl;

    const char* messages[] = {
        "temperature=25",
        "humidity=60"
    };


    char buffer[1025]{};

    for (const char* message : messages)
    {
        // 发送一条完整消息
        if (!send_message(
                client_fd,
                message,
                strlen(message)))
        {
            std::cerr << "Send failed" << std::endl;
            break;
        }

        // 接收服务端响应
        if (!recv_message(client_fd, buffer, 1024))
        {
            std::cerr << "Receive failed" << std::endl;
            break;
        }

        std::cout << "Server response: "
                  << buffer << std::endl;
    }
    close(client_fd);
    return 0;

}