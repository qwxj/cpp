#include <iostream>
#include <cstring>
#include <cerrno>

#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sys/socket.h>

using namespace std;

// 设置文件描述符为非阻塞模式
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


int main()
{

    //创建 TCP Socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket");
        return 1;
    }

    // 设置端口复用
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    // 绑定地址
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

    //监听
    if (listen(server_fd, 10) == -1)
    {
        perror("listen");
        close(server_fd);
        return 1;
    }

    cout << "Server listening on port 8080" << endl;


    //等待客户端连接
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

    //设置客户端 Socket 为非阻塞
    if (!set_nonblocking(client_fd))
    {
        close(client_fd);
        close(server_fd);
        return 1;
    }

    cout << "Client socket set to NONBLOCK mode" << endl;

    // 尝试接收数据
    char buffer[1024]{};

    for (int i = 0; i < 2; ++i)
    {
        cout << "\nCalling recv, count: " << i + 1 << endl;

        int len = recv(client_fd, buffer, sizeof(buffer), 0);

        if (len > 0)
        {
            cout << "Received: " << len << " bytes" << endl;
            cout << "Data: " << string(buffer, len) << endl;
        }
        else if (len == 0)
        {
            cout << "Client disconnected" << endl;
            break;
        }
        else if (errno == EAGAIN || errno == EWOULDBLOCK)
        {
            cout << "No data available" << endl;
        }
        else if (errno == EINTR)
        {
            --i;
            continue;
        }
        else
        {
            perror("recv");
            break;
        }

        sleep(2);
    }



    // char buffer[1024]{};

    // cout << "Calling recv..." << endl;

    // int len = recv(client_fd, buffer, sizeof(buffer), 0);

    // if (len > 0)
    // {
    //     cout << "Received " << len << " bytes: "
    //          << string(buffer, len) << endl;
    // }
    // else if (len == 0)
    // {
    //     cout << "Client disconnected" << endl;
    // }
    // else
    // {
    //     if (errno == EAGAIN || errno == EWOULDBLOCK)
    //     {
    //         cout << "No data available, recv returned immediately."
    //              << endl;
    //         cout << "errno: " << errno << endl;
    //     }
    //     else if (errno == EINTR)
    //     {
    //         cout << "recv interrupted by signal" << endl;
    //     }
    //     else
    //     {
    //         perror("recv");
    //     }
    // }

    close(client_fd);
    close(server_fd);

    return 0;

}
