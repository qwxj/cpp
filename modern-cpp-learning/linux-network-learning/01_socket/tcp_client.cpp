#include<iostream>
#include <cstring>
#include <sys/socket.h>
#include<arpa/inet.h>
#include <unistd.h>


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

    const char* message = "Hello Server!";

    send(client_fd, message, strlen(message), 0);

    char buffer[1024]{};

    int recv_len = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

    if (recv_len > 0)
    {
        std::cout<<"Server response: "<< buffer << std::endl;
    }
    else if (recv_len == 0)
    {
        std::cout<<"Server closed connection"<< std::endl;
    }
    else
    {
        perror("recv");
    }
    close(client_fd);
    return 0;

}