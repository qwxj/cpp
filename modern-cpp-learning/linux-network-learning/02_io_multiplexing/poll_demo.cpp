#include <iostream>
#include <cstring>
#include <cerrno>
#include <vector>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <poll.h>
#include <unistd.h>

int main()
{
    // 1. 创建 TCP Socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket");
        return -1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    // 2. 绑定地址
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd,
             (sockaddr*)&server_addr,
             sizeof(server_addr)) == -1)
    {
        perror("bind");
        close(server_fd);
        return -1;
    }

    // 3. 开始监听
    if (listen(server_fd, 10) == -1)
    {
        perror("listen");
        close(server_fd);
        return -1;
    }

    std::cout << "Poll server listening on 8080..."
              << std::endl;

    // 4. 创建 pollfd 数组
    std::vector<pollfd> fds;

    // 首先添加监听 Socket
    pollfd server_event{};
    server_event.fd = server_fd;
    server_event.events = POLLIN;

    fds.push_back(server_event);

    while (true)
    {
        // 5. 等待文件描述符就绪
        int ret = poll(
            fds.data(),
            fds.size(),
            -1
        );

        if (ret == -1)
        {
            if (errno == EINTR)
                continue;

            perror("poll");
            break;
        }

        // 6. 遍历所有文件描述符
        for (size_t i = 0; i < fds.size(); )
        {
            short events = fds[i].revents;
            int current_fd = fds[i].fd;

            // 没有事件，检查下一个
            if (events == 0)
            {
                ++i;
                continue;
            }

            // 7. 监听 Socket 有新连接
            if (current_fd == server_fd)
            {
                if (events & POLLIN)
                {
                    sockaddr_in client_addr{};
                    socklen_t client_len =
                        sizeof(client_addr);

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

                        pollfd client_event{};
                        client_event.fd = client_fd;
                        client_event.events = POLLIN;

                        fds.push_back(client_event);
                    }
                    else
                    {
                        perror("accept");
                    }
                }

                ++i;
                continue;
            }
            
            // 8. 客户端 Socket 有数据可读
            bool should_close = false;

            if (events & POLLIN)
            {
                char buffer[1024]{};

                ssize_t len = recv(
                    current_fd,
                    buffer,
                    sizeof(buffer),
                    0
                );

                if (len > 0)
                {
                    std::cout << "Client "
                              << current_fd
                              << " says: "
                              << std::string(buffer, len)
                              << std::endl;

                    const char* response = "Server received";

                    if (send(current_fd,
                             response,
                             strlen(response),
                             MSG_NOSIGNAL) == -1)
                    {
                        perror("send");
                        should_close = true;
                    }
                }
                else if (len == 0)
                {
                    std::cout << "Client disconnected: "
                              << current_fd << std::endl;

                    should_close = true;
                }
                else if (errno != EINTR)
                {
                    perror("recv");
                    should_close = true;
                }
            }
        // 9. 检查异常事件
            if (events & (POLLERR | POLLHUP | POLLNVAL))
            {
                should_close = true;
            }

            // 10. 删除已经断开的客户端
            if (should_close)
            {
                close(current_fd);

                // 删除当前元素，后面的元素会前移
                fds.erase(fds.begin() + i);
            }
            else
            {
                ++i;
            }
        }
    }

    // 11. 释放资源
    for (const auto& pfd : fds)
    {
        if (pfd.fd != server_fd)
            close(pfd.fd);
    }

    close(server_fd);

    return 0;
}

