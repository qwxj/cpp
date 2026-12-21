#include <iostream>
#include <cstdint>
#include <cerrno>
#include <cstring>

#include <unistd.h>
#include <sys/eventfd.h>

using namespace std;

int main()
{
    int event_fd = eventfd(0,0);
    if (event_fd == -1)
    {
        perror("eventfd");
        return 1;
    }
    cout << "eventfd created:" << event_fd << endl;

    uint64_t value = 5;
    ssize_t n = write(event_fd, &value, sizeof(value));
    if (n != sizeof(value))
    {
        perror("write");
        close(event_fd);
        return 1;
    }
    cout << "Write value:" << value << endl;

    uint64_t result = 0;
    n = read(event_fd, &result, sizeof(result));
    if (n != sizeof(result))
    {
        perror("read");
        close(event_fd);
        return 1;
    }
    cout << "Read value: " << result << endl;
    close(event_fd);

    return 0;
}