
#include <iostream>
#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include<unistd.h>

int main()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(server_fd==-1)
    {
        perror("socket");
        return -1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;


    if(bind(server_fd,(sockaddr*)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("bind");
        close(server_fd);
        return -1;
    }


    if(listen(server_fd, 5) == -1)
    {
        perror("listen");
        close(server_fd);
        return -1;
    }

    std::cout<<"listen port 8080"<<std::endl;

    while(true){
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (sockaddr*)&client_addr, &client_len);

        if(client_fd == -1)
        {
            perror("accept");
            close(server_fd);
            return -1;
        }

        std::cout << "Client connected: "
                << inet_ntoa(client_addr.sin_addr)
                << std::endl;

        char buffer[1024]{};

        int recv_len = recv(
            client_fd,
            buffer,
            sizeof(buffer) - 1,
            0
        );


        if (recv_len > 0)
        {
            std::cout << "Received: "
                    << buffer << std::endl;

            const char* response = "Hello Client! here is server.";

            send(
                client_fd,
                response,
                strlen(response),
                0
            );
        }
        else if (recv_len == 0)
        {
            std::cout << "Client disconnected"
                    << std::endl;
        }
        else
        {
            perror("recv");
        }


        close(client_fd);
    }
    close(server_fd);

    return 0;

}