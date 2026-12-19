
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/epoll.h>

int main()
{
    int server_fd = socket(AF_INET,SOCK_STREAM,0);
    if(server_fd == -1)
    {
        perror("socket");
        return -1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    
               sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (sockaddr*)&addr, sizeof(addr)) == -1)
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


    //创建 epoll 实例
    int epfd = epoll_create1(0);

    if (epfd == -1)
    {
        perror("epoll_create1");
        close(server_fd);
        return -1;
    }


    // 将监听socket添加到epoll
    epoll_event ev{};
    ev.events = EPOLLIN;
    ev.data.fd = server_fd;

    if (epoll_ctl(epfd, EPOLL_CTL_ADD, server_fd, &ev) == -1)
    {
        perror("epoll_ctl ADD server");
        close(epfd);
        close(server_fd);
        return -1;
    }

    std::cout << "Epoll server started, port: 8080\n";

    epoll_event events[1024];

    while(true)
    {
        int n = epoll_wait(epfd, events, 1024, -1);
        if(n == -1)
        {
            if (errno == EINTR)
                continue;
            perror("epoll_wait");
            break;
        }


        // 遍历返回的就绪事件
        for(int i=0;i<n;i++)
        {
            int current_fd = events[i].data.fd;
            uint32_t revents = events[i].events;

            std::cout << "fd: " << current_fd
                        << " events: " << revents
                        << std::endl;

            // 监听socket就绪没接收新的连接
            if(current_fd == server_fd)
            {
                int client_fd = accept(server_fd, nullptr, nullptr);
                if(client_fd == -1)
                {
                    perror("accept");
                    continue;
                }

                // 将新客户端连接加入epoll
                epoll_event client_ev{};
                client_ev.events = EPOLLIN | EPOLLRDHUP;
                client_ev.data.fd = client_fd;

                if (epoll_ctl(epfd, EPOLL_CTL_ADD,
                              client_fd, &client_ev) == -1)
                {
                    perror("epoll_ctl ADD client");
                    close(client_fd);
                    continue;
                }

                std::cout << "New client: "
                          << client_fd << '\n';

            }
            else
            {
                if (revents & EPOLLIN)
                {
                    char buffer[50]{};

                    int len = recv(current_fd, buffer,
                                   sizeof(buffer), 0);
                    std::cout << "recv len: " << len << std::endl;
                    
                    if (len > 0)
                    {
                        std::cout << "Client "
                                  << current_fd << ": "
                                  << std::string(buffer, len)
                                  << '\n';

                        const char response[] = "Server received";
                        send(current_fd, response,
                             sizeof(response) - 1, 0);
                    }
                    else if (len == 0)
                    {
                        std::cout << "Client disconnected: "
                                  << current_fd << '\n';

                        epoll_ctl(epfd, EPOLL_CTL_DEL,
                                  current_fd, nullptr);
                        close(current_fd);
                    }
                    else
                    {
                        perror("recv");

                        epoll_ctl(epfd, EPOLL_CTL_DEL,
                                  current_fd, nullptr);
                        close(current_fd);
                    }
                }
                else if (revents & (EPOLLERR | EPOLLHUP | EPOLLRDHUP))
                {
                    std::cout << "Client closed: "
                              << current_fd << '\n';

                    epoll_ctl(epfd, EPOLL_CTL_DEL,
                              current_fd, nullptr);
                    close(current_fd);
                }

            }
        }

    }

    close(epfd);
    close(server_fd);
    

    return 0;
}
