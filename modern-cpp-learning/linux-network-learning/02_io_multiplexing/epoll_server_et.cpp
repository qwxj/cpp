#include <iostream>
#include <string>
#include <cerrno>
#include <cstring>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/epoll.h>

bool set_nonblocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);

    if (flags == -1)
        return false;

    return fcntl(fd, F_SETFL, flags | O_NONBLOCK) != -1;
}


void close_client(int epfd, int fd)
{
    epoll_ctl(epfd, EPOLL_CTL_DEL, fd, nullptr);
    close(fd);
    std::cout << "Client closed: " << fd << std::endl;
}

int main()
{
    // 创建监听 socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket");
        return -1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    //设置监听 socket 为非阻塞
    if (!set_nonblocking(server_fd))
    {
        perror("set server nonblocking");
        close(server_fd);
        return -1;
    }


    //绑定端口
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

    
    //开始监听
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

    // 将监听 socket 加入 epoll，使用 ET
    epoll_event ev{};
    ev.events = EPOLLIN | EPOLLET;
    ev.data.fd = server_fd;

    if (epoll_ctl(epfd, EPOLL_CTL_ADD, server_fd, &ev) == -1)
    {
        perror("epoll_ctl server");
        close(epfd);
        close(server_fd);
        return -1;
    }

    std::cout << "Epoll ET server started, port: 8080\n";

    epoll_event events[1024];


    while (true)
    {
        //等待就绪事件
        int n = epoll_wait(epfd, events, 1024, -1);

        if (n == -1)
        {
            if (errno == EINTR)
                continue;

            perror("epoll_wait");
            break;
        }

        //遍历本次返回的就绪事件
        for (int i = 0; i < n; ++i)
        {
            int current_fd = events[i].data.fd;
            uint32_t revents = events[i].events;

            //监听 socket 就绪：循环 accept
            if (current_fd == server_fd)
            {
                while (true)
                {
                    int client_fd = accept(server_fd,
                                           nullptr, nullptr);

                    if (client_fd == -1)
                    {
                        if (errno == EINTR)
                            continue;

                        if (errno == EAGAIN ||errno == EWOULDBLOCK)
                            break;

                        perror("accept");
                        break;
                    }

                    // 设置客户端 socket 非阻塞
                    if (!set_nonblocking(client_fd))
                    {
                        perror("set client nonblocking");
                        close(client_fd);
                        continue;
                    }

                    // 添加客户端到 epoll
                    epoll_event client_ev{};
                    client_ev.events =EPOLLIN | EPOLLRDHUP | EPOLLET;
                    client_ev.data.fd = client_fd;

                    if (epoll_ctl(epfd, EPOLL_CTL_ADD,
                                  client_fd, &client_ev) == -1)
                    {
                        perror("epoll_ctl client");
                        close(client_fd);
                        continue;
                    }

                    std::cout << "New client: "<< client_fd << std::endl;
                }
            }
            else
            {
                bool closed = false;

                //客户端可读：循环 recv
                if (revents & EPOLLIN)
                {
                    while (true)
                    {
                        char buffer[50]{};

                        int len = recv(current_fd, buffer,
                                       sizeof(buffer), 0);

                        if (len > 0)
                        {
                            std::cout << "recv len: "<< len << std::endl;

                            std::cout << "Client "<< current_fd << ": "<< std::string(buffer, len)<< std::endl;

                            const char response[] ="Server received";

                            ssize_t sent = send(current_fd,response,sizeof(response) - 1,MSG_NOSIGNAL);

                            if (sent == -1 && errno != EAGAIN &&errno != EWOULDBLOCK &&errno != EINTR)
                            {
                                perror("send");
                                closed = true;
                                break;
                            }
                        }
                        else if (len == 0)
                        {
                            closed = true;
                            break;
                        }
                        else
                        {
                            if (errno == EINTR)
                                continue;

                            if (errno == EAGAIN ||
                                errno == EWOULDBLOCK)
                            {
                                std::cout<< "接收缓冲区已读完，等待下一次事件"<< std::endl;
                                break;
                            }

                            perror("recv");
                            closed = true;
                            break;
                        }
                    }
                }

                //处理连接异常或对端关闭
                if (!closed &&
                    (revents & (EPOLLERR | EPOLLHUP |
                                EPOLLRDHUP)))
                {
                    closed = true;
                }

                if (closed)
                {
                    close_client(epfd, current_fd);
                }
            }
        }
    }

    close(epfd);
    close(server_fd);

    return 0;

}