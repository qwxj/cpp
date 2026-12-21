#include <iostream>
#include <cstdint>
#include <cerrno>
#include <cstring>
#include <unistd.h>
#include <sys/epoll.h>
#include <sys/eventfd.h>

using namespace std;

int main()
{
    int event_fd = eventfd(0,EFD_NONBLOCK);
    if (event_fd == -1)
    {
        perror("eventfd");
        return 1;
    }

    cout << "eventfd created: " << event_fd << endl;

    int epfd = epoll_create1(0);
    if (epfd == -1)
    {
        perror("epoll_create1");
        close(event_fd);
        return 1;
    }

    epoll_event event{};
    event.events = EPOLLIN;
    event.data.fd = event_fd;

    if (epoll_ctl(epfd, EPOLL_CTL_ADD, event_fd, &event) == -1)
    {
        perror("epoll_ctl");
        close(event_fd);
        close(epfd);
        return 1;
    }
    cout << "eventfd registered to epoll" << endl;


    uint64_t value = 3;
    if (write(event_fd, &value, sizeof(value)) != sizeof(value))
    {
        perror("write");
        close(event_fd);
        close(epfd);
        return 1;
    }
    cout << "Write eventfd: " << value << endl;


    epoll_event events[10]{};

    int n = epoll_wait(epfd, events, 10, 3000);

    if (n == -1)
    {
        perror("epoll_wait");
    }
    else if (n == 0)
    {
        cout << "epoll timeout" << endl;
    }
    else
    {
        cout << "epoll events: " << n << endl;

        for (int i = 0; i < n; ++i)
        {
            int current_fd = events[i].data.fd;

            if (current_fd == event_fd &&
                (events[i].events & EPOLLIN))
            {
                cout << "eventfd readable!" << endl;

                // 6. 读取 eventfd 计数
                uint64_t result = 0;

                ssize_t ret = read(
                    event_fd,
                    &result,
                    sizeof(result)
                );

                if (ret == sizeof(result))
                {
                    cout << "Read eventfd: "
                         << result << endl;
                }
                else
                {
                    perror("read");
                }
            }
        }
    }


    uint64_t value2 = 5;
    write(event_fd, &value2, sizeof(value2));

    int n2 = epoll_wait(epfd, events, 10, 3000);

    if (n2 > 0)
    {
        uint64_t result2 = 0;
        read(event_fd, &result2, sizeof(result2));

        cout << "Second read: " << result2 << endl;
    }



    close(event_fd);
    close(epfd);

    return 0;

}