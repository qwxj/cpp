
#include <iostream>
#include <cerrno>
#include <cstring>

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
    // 1. 创建监听 socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    int flags = fcntl(server_fd, F_GETFL, 0);
    fcntl(server_fd, F_SETFL, flags | O_NONBLOCK);

    int reuse = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &reuse, sizeof(reuse));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, SOMAXCONN);

    cout << "ET server started: " << PORT << endl;

    // 2. 创建 epoll
    int epfd = epoll_create1(0);

    // 3. 注册监听 socket
    epoll_event server_event{};
    server_event.events = EPOLLIN | EPOLLET;
    server_event.data.fd = server_fd;

    epoll_ctl(epfd, EPOLL_CTL_ADD,
              server_fd, &server_event);

    epoll_event events[MAX_EVENTS];

    while (true)
    {
        cout << "\nWaiting for events..." << endl;

        int count = epoll_wait(
            epfd, events, MAX_EVENTS, 3000
        );

        if (count == -1)
        {
            if (errno == EINTR)
                continue;

            perror("epoll_wait");
            break;
        }

        if (count == 0)
        {
            cout << "epoll_wait timeout" << endl;
            continue;
        }

        for (int i = 0; i < count; ++i)
        {
            int fd = events[i].data.fd;

            // 4. 新连接
            if (fd == server_fd)
            {
                while (true)
                {
                    int client_fd = accept4(
                        server_fd, nullptr, nullptr,
                        SOCK_NONBLOCK | SOCK_CLOEXEC
                    );

                    if (client_fd == -1)
                    {
                        if (errno == EINTR)
                            continue;

                        if (errno == EAGAIN ||
                            errno == EWOULDBLOCK)
                            break;

                        perror("accept4");
                        break;
                    }

                    cout << "New client: " << client_fd << endl;

                    epoll_event client_event{};
                    client_event.events = EPOLLIN | EPOLLET;
                    client_event.data.fd = client_fd;

                    epoll_ctl(epfd, EPOLL_CTL_ADD,
                              client_fd, &client_event);
                }

                continue;
            }

            // 5. 每次事件只读取一次，最多 30 字节
            char buffer[30];
            while (true)
            {
                ssize_t n = recv(fd, buffer, sizeof(buffer), 0);

                if (n > 0)
                {
                    cout << "Received " << n << " bytes: ";
                    cout.write(buffer, n);
                    cout << endl;
                }
                else if (n == 0)
                {
                    cout << "Client disconnected" << endl;
                    break;
                }
                else
                {
                    if (errno == EINTR)
                    {
                        continue;
                    }

                    if (errno == EAGAIN || errno == EWOULDBLOCK)
                    {
                        cout << "Read completed: EAGAIN" << endl;
                        break;
                    }

                    perror("recv");
                    break;
                }
            }
        }
    }

    close(epfd);
    close(server_fd);

    return 0;
}
