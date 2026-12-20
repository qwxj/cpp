#include <iostream>
#include <string>
#include <cerrno>
#include <cstring>

#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/epoll.h>

using namespace std;

bool set_nonblocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);

    if (flags == -1)
    {
        perror("fcntl F_GETFL");
        return false;
    }

    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1)
    {
        perror("fcntl F_SETFL");
        return false;
    }

    return true;
}


// 尽可能发送数据
// 返回 true 表示全部发送完成
// 返回 false 表示遇到 EAGAIN，需要等待 EPOLLOUT
bool send_data(int fd,
               const string& data,
               size_t& offset)
{
    while (offset < data.size())
    {
        ssize_t len = send(
            fd,
            data.data() + offset,
            data.size() - offset,
            MSG_NOSIGNAL
        );

        if (len > 0)
        {
            offset += static_cast<size_t>(len);

            cout << "Sent: " << offset
                 << " / " << data.size() << endl;
        }
        else if (len == -1)
        {
            if (errno == EINTR)
            {
                continue;
            }

            if (errno == EAGAIN || errno == EWOULDBLOCK)
            {
                cout << "Send buffer is full, waiting EPOLLOUT..."
                     << endl;
                return false;
            }

            perror("send");
            throw runtime_error("send failed");
        }
        else
        {
            throw runtime_error("send returned 0");
        }
    }

    return true;
}

int main()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd == -1)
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



    sockaddr_in client_addr{};
    socklen_t client_len = sizeof(client_addr);

    int client_fd = accept(server_fd,(sockaddr*)&client_addr,&client_len);

    if (client_fd == -1)
    {
        perror("accept");
        close(server_fd);
        return 1;
    }

    cout << "Client connected, fd: " << client_fd << endl;

    if (!set_nonblocking(client_fd))
    {
        close(client_fd);
        close(server_fd);
        return 1;
    }

    int send_buf_size = 4096;

    if (setsockopt(client_fd, SOL_SOCKET, SO_SNDBUF,
                   &send_buf_size, sizeof(send_buf_size)) == -1)
    {
        perror("setsockopt SO_SNDBUF");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    string send_buffer(16 * 1024 * 1024, 'A');

    size_t send_offset = 0;

    cout << "Data size: " << send_buffer.size() << " bytes"
         << endl;



    int epfd = epoll_create1(0);
    if (epfd == -1)
    {
        perror("epoll_create1");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    try
    {
        // 7. 先尝试直接发送
        bool finished = send_data(
            client_fd,
            send_buffer,
            send_offset
        );

        if (finished)
        {
            cout << "All data sent!" << endl;
        }
        else
        {
            // 8. 遇到 EAGAIN，注册 EPOLLOUT
            epoll_event event{};
            event.events = EPOLLOUT | EPOLLET;
            event.data.fd = client_fd;

            if (epoll_ctl(epfd, EPOLL_CTL_ADD,
                          client_fd, &event) == -1)
            {
                perror("epoll_ctl ADD");
                throw runtime_error("epoll_ctl failed");
            }

            cout << "EPOLLOUT registered." << endl;

            epoll_event events[10];

            while (true)
            {
                int n = epoll_wait(epfd, events, 10, -1);

                if (n == -1)
                {
                    if (errno == EINTR)
                        continue;

                    perror("epoll_wait");
                    throw runtime_error("epoll_wait failed");
                }

                for (int i = 0; i < n; ++i)
                {
                    uint32_t revents = events[i].events;

                    if (revents & (EPOLLERR | EPOLLHUP))
                    {
                        throw runtime_error("Socket error or hangup");
                    }

                    if (revents & EPOLLOUT)
                    {
                        cout << "\nEPOLLOUT triggered!" << endl;

                        finished = send_data(
                            client_fd,
                            send_buffer,
                            send_offset
                        );

                        if (finished)
                        {
                            cout << "\nAll data sent!" << endl;

                            epoll_ctl(
                                epfd,
                                EPOLL_CTL_DEL,
                                client_fd,
                                nullptr
                            );

                            goto send_finished;
                        }
                    }
                }
            }
        }

    send_finished:
        cout << "Total sent: " << send_offset << " bytes" << endl;
    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << endl;
    }

    close(epfd);
    close(client_fd);
    close(server_fd);


    return 0;
}
