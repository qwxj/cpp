
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <fcntl.h>
#include <cerrno>

#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/epoll.h>

using namespace std;

bool set_nonblocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);

    if (flags == -1)
        return false;

    return fcntl(fd, F_SETFL, flags | O_NONBLOCK) != -1;
}

int main()
{
    // 创建 TCP Socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket");
        return 1;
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
        return 1;
    }

    if (listen(server_fd, 10) == -1)
    {
        perror("listen");
        close(server_fd);
        return 1;
    }

    cout << "Server listening on port 8080" << endl;

    // 等待客户端连接
    sockaddr_in client_addr{};
    socklen_t client_len = sizeof(client_addr);

    int client_fd = accept(server_fd,
                           (sockaddr*)&client_addr,
                           &client_len);

    if (client_fd == -1)
    {
        perror("accept");
        close(server_fd);
        return 1;
    }

    cout << "Client connected, fd: " << client_fd << endl;

    set_nonblocking(client_fd);

    // 创建 epoll
    int epfd = epoll_create1(0);

    if (epfd == -1)
    {
        perror("epoll_create1");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    // 注册可写事件
    epoll_event event{};
    event.events = EPOLLOUT | EPOLLET;
    event.data.fd = client_fd;

    if (epoll_ctl(epfd, EPOLL_CTL_ADD, client_fd, &event) == -1)
    {
        perror("epoll_ctl");
        close(epfd);
        close(client_fd);
        close(server_fd);
        return 1;
    }

    cout << "Waiting for EPOLLOUT..." << endl;

    epoll_event events[10];

    while (true)
    {
        int n = epoll_wait(epfd, events, 10, -1);

        if (n == -1)
        {
            if (errno == EINTR)
                continue;

            perror("epoll_wait");
            break;
        }

        for (int i = 0; i < n; ++i)
        {
            if (events[i].events & EPOLLOUT)
            {
                cout << "EPOLLOUT triggered!" << endl;

                cout << "Socket is writable now." << endl;

                // 本次实验只观察事件，避免持续打印
                epoll_ctl(epfd, EPOLL_CTL_DEL, client_fd, nullptr);
                break;
            }
        }

        break;
    }

    close(epfd);
    close(client_fd);
    close(server_fd);

    return 0;
}
