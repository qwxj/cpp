#include <iostream>
#include <string>
#include <cstring>
#include <cerrno>
#include <stdexcept>

#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/epoll.h>

using namespace std;

constexpr int PORT = 8080;
constexpr int MAX_EVENTS = 10;

int main()
{
    //创建监听 socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1)
    {
        perror("socket");
        return 1;
    }

    int reuse = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &reuse, sizeof(reuse));

    // 设置监听 socket 为非阻塞
    int flags = fcntl(server_fd, F_GETFL, 0);
    fcntl(server_fd, F_SETFL, flags | O_NONBLOCK);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (sockaddr*)&addr, sizeof(addr)) == -1)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, SOMAXCONN) == -1)
    {
        perror("listen");
        close(server_fd);
        return 1;
    }

    cout << "Server listening on port " << PORT << endl;

    //创建 epoll
    int epfd = epoll_create1(0);
    if (epfd == -1)
    {
        perror("epoll_create1");
        close(server_fd);
        return 1;
    }

    // 注册监听 socket
    epoll_event server_event{};
    server_event.events = EPOLLIN | EPOLLET;
    server_event.data.fd = server_fd;

    if (epoll_ctl(epfd, EPOLL_CTL_ADD,
                  server_fd, &server_event) == -1)
    {
        perror("epoll_ctl ADD server");
        return 1;
    }

    int client_fd = -1;

    // 应用程序自己的发送缓冲区
    string send_buffer;
    size_t send_offset = 0;

    // 修改客户端关注的事件
    auto modify_client_events = [&](bool enable_write)
    {
        epoll_event event{};

        event.events = EPOLLIN | EPOLLRDHUP | EPOLLET;

        if (enable_write)
        {
            event.events |= EPOLLOUT;
        }

        event.data.fd = client_fd;

        if (epoll_ctl(epfd, EPOLL_CTL_MOD,
                      client_fd, &event) == -1)
        {
            perror("epoll_ctl MOD");
            return false;
        }

        cout << "MOD: EPOLLOUT "
             << (enable_write ? "ENABLED" : "DISABLED")
             << endl;

        return true;
    };

    // 尝试发送缓冲区中的数据
    auto flush_output = [&]()
    {
        while (send_offset < send_buffer.size())
        {
            ssize_t n = send(
                client_fd,
                send_buffer.data() + send_offset,
                send_buffer.size() - send_offset,
                MSG_NOSIGNAL
            );

            if (n > 0)
            {
                send_offset += static_cast<size_t>(n);
                continue;
            }

            if (n == -1 && errno == EINTR)
            {
                continue;
            }

            if (n == -1 &&
                (errno == EAGAIN || errno == EWOULDBLOCK))
            {
                cout << "Send buffer full, wait EPOLLOUT"
                     << endl;
                return true;
            }

            perror("send");
            return false;
        }

        // 全部数据已交给本地内核发送缓冲区
        send_buffer.clear();
        send_offset = 0;

        cout << "All data accepted by send()" << endl;

        // 发送完成，关闭 EPOLLOUT 监听
        return modify_client_events(false);
    };

    // epoll 事件循环
    epoll_event events[MAX_EVENTS];

    while (true)
    {
        int count = epoll_wait(epfd, events, MAX_EVENTS, -1);

        if (count == -1)
        {
            if (errno == EINTR)
            {
                continue;
            }

            perror("epoll_wait");
            break;
        }

        for (int i = 0; i < count; ++i)
        {
            int current_fd = events[i].data.fd;
            uint32_t revents = events[i].events;

            // 监听 socket：处理新连接
            if (current_fd == server_fd)
            {
                while (true)
                {
                    int fd = accept4(
                        server_fd,
                        nullptr,
                        nullptr,
                        SOCK_NONBLOCK | SOCK_CLOEXEC
                    );

                    if (fd == -1)
                    {
                        if (errno == EINTR)
                        {
                            continue;
                        }

                        if (errno == EAGAIN ||
                            errno == EWOULDBLOCK)
                        {
                            break;
                        }

                        perror("accept4");
                        break;
                    }

                    if (client_fd != -1)
                    {
                        cout << "Only one client is supported"
                             << endl;
                        close(fd);
                        continue;
                    }

                    client_fd = fd;

                    cout << "New client: "
                         << client_fd << endl;

                    epoll_event client_event{};
                    client_event.events =
                        EPOLLIN | EPOLLRDHUP | EPOLLET;
                    client_event.data.fd = client_fd;

                    if (epoll_ctl(epfd, EPOLL_CTL_ADD,
                                  client_fd, &client_event) == -1)
                    {
                        perror("epoll_ctl ADD client");
                        close(client_fd);
                        client_fd = -1;
                    }
                }

                continue;
            }

            // 客户端 socket 事件
            if (current_fd != client_fd)
            {
                continue;
            }

            bool disconnected = false;

            if (revents & (EPOLLERR | EPOLLHUP))
            {
                cout << "Client error or hangup" << endl;
                disconnected = true;
            }

            // 客户端发送数据：EPOLLIN
            if (!disconnected && (revents & EPOLLIN))
            {
                char buffer[1024];

                while (true)
                {
                    ssize_t n = recv(
                        client_fd,
                        buffer,
                        sizeof(buffer),
                        0
                    );

                    if (n > 0)
                    {
                        string received(buffer,
                                        static_cast<size_t>(n));

                        cout << "Received: " << received;

                        send_buffer += "[Server Reply] ";
                        send_buffer += received;
                    }
                    else if (n == 0)
                    {
                        cout << "Client disconnected" << endl;
                        disconnected = true;
                        break;
                    }
                    else
                    {
                        if (errno == EINTR)
                        {
                            continue;
                        }

                        if (errno == EAGAIN ||
                            errno == EWOULDBLOCK)
                        {
                            break;
                        }

                        perror("recv");
                        disconnected = true;
                        break;
                    }
                }

                // 有待发送数据，开启 EPOLLOUT
                if (!disconnected && !send_buffer.empty())
                {
                    if (modify_client_events(true))
                    {
                        if (!flush_output())
                        {
                            disconnected = true;
                        }
                    }
                    else
                    {
                        disconnected = true;
                    }
                }
            }

            //socket 可写：EPOLLOUT
            else if (!disconnected && (revents & EPOLLOUT))
            {
                cout << "EPOLLOUT triggered!" << endl;

                if (!flush_output())
                {
                    disconnected = true;
                }
            }

            if (disconnected)
            {
                epoll_ctl(epfd, EPOLL_CTL_DEL,
                          client_fd, nullptr);

                close(client_fd);
                client_fd = -1;

                send_buffer.clear();
                send_offset = 0;

                cout << "Client closed" << endl;
            }
        }
    }

    if (client_fd != -1)
    {
        close(client_fd);
    }

    close(epfd);
    close(server_fd);

    return 0;
}


