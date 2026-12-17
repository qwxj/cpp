#include <iostream>
#include <cstring>
#include <cerrno>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <unistd.h>


int main()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1)
    {
        perror("socket");
        return -1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (sockaddr*)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("bind");
        close(server_fd);
        return -1;
    }

    if (listen(server_fd, 10) == -1)
    {
        perror("listen");
        close(server_fd);
        return -1;
    }

    std::cout << "Select server listening on 8080..."<< std::endl;


    while (true)
    {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(server_fd, &readfds);
        int max_fd = server_fd;
        static int clients[FD_SETSIZE]{};

        for (int i = 0; i < FD_SETSIZE; ++i)
        {
            if (clients[i] > 0)
            {
                FD_SET(clients[i], &readfds);

                if (clients[i] > max_fd)
                    max_fd = clients[i];
            }
        }
        

        int ret = select(max_fd + 1, &readfds, nullptr, nullptr, nullptr);
        if (ret == -1)
        {
            if (errno == EINTR)
                continue;

            perror("select");
            break;
        }

        //检查监听Socket是否有新连接
        if (FD_ISSET(server_fd, &readfds))
        {
            sockaddr_in client_addr{};
            socklen_t client_len = sizeof(client_addr);

            int client_fd = accept(
                server_fd,
                (sockaddr*)&client_addr,
                &client_len
            );

            if (client_fd != -1)
            {
                std::cout << "New client: "
                          << inet_ntoa(client_addr.sin_addr)
                          << ", fd=" << client_fd
                          << std::endl;

                if (client_fd >= FD_SETSIZE)
                {
                    std::cerr << "fd exceeds FD_SETSIZE"
                              << std::endl;
                    close(client_fd);
                }
                else
                {
                    bool inserted = false;

                    for (int i = 0; i < FD_SETSIZE; ++i)
                    {
                        if (clients[i] == 0)
                        {
                            clients[i] = client_fd;
                            inserted = true;
                            break;
                        }
                    }

                    if (!inserted)
                    {
                        std::cerr << "Client table is full"
                                  << std::endl;
                        close(client_fd);
                    }
                }
            }
            else
            {
                perror("accept");
            }
        }

        //检查已有客户端是否有数据
        for (int i = 0; i < FD_SETSIZE; ++i)
        {
            int client_fd = clients[i];

            if (client_fd <= 0)
                continue;

            if (FD_ISSET(client_fd, &readfds))
            {
                char buffer[1024]{};

                ssize_t len = recv(
                    client_fd,
                    buffer,
                    sizeof(buffer),
                    0
                );

                if (len > 0)
                {
                    std::cout << "Client "
                              << client_fd
                              << " says: "
                              << std::string(buffer, len)
                              << std::endl;

                    const char* response = "Server received";

                    if (send(client_fd, response,
                             strlen(response), MSG_NOSIGNAL) == -1)
                    {
                        perror("send");
                    }
                }
                else if (len == 0)
                {
                    std::cout << "Client disconnected: "
                              << client_fd << std::endl;

                    close(client_fd);
                    clients[i] = 0;
                }
                else if (errno != EINTR)
                {
                    perror("recv");
                    close(client_fd);
                    clients[i] = 0;
                }
            }
        }
    }

    close(server_fd);

    return 0;

}