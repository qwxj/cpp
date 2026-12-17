
#pragma once

#include <cstdint>
#include <cerrno>
#include <arpa/inet.h>
#include <sys/socket.h>

// 完整发送指定长度的数据
inline bool send_all(int fd, const void* data, size_t len)
{
    const char* ptr = static_cast<const char*>(data);
    size_t total = 0;

    while (total < len)
    {
        ssize_t ret = send(
            fd,
            ptr + total,
            len - total,
            0
        );

        if (ret > 0)
        {
            total += static_cast<size_t>(ret);
        }
        else if (ret == -1 && errno == EINTR)
        {
            continue;
        }
        else
        {
            return false;
        }
    }

    return true;
}

// 完整接收指定长度的数据
inline bool recv_all(int fd, void* data, size_t len)
{
    char* ptr = static_cast<char*>(data);
    size_t total = 0;

    while (total < len)
    {
        ssize_t ret = recv(
            fd,
            ptr + total,
            len - total,
            0
        );

        if (ret > 0)
        {
            total += static_cast<size_t>(ret);
        }
        else if (ret == -1 && errno == EINTR)
        {
            continue;
        }
        else
        {
            return false;
        }
    }

    return true;
}

// 发送一条完整消息
inline bool send_message(int fd, const char* data, uint32_t len)
{
    uint32_t net_len = htonl(len);

    if (!send_all(fd, &net_len, sizeof(net_len)))
        return false;

    if (len > 0 && !send_all(fd, data, len))
        return false;

    return true;
}

// 接收一条完整消息
inline bool recv_message(int fd, char* buffer, uint32_t max_len)
{
    uint32_t net_len = 0;

    // 读取消息头
    if (!recv_all(fd, &net_len, sizeof(net_len)))
        return false;

    uint32_t len = ntohl(net_len);

    // 防止非法长度导致缓冲区越界
    if (len > max_len)
        return false;

    // 读取消息体
    if (len > 0 && !recv_all(fd, buffer, len))
        return false;

    buffer[len] = '\0';

    return true;
}
