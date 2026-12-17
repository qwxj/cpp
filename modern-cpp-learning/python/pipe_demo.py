import os

# 创建匿名管道
read_fd, write_fd = os.pipe()

pid = os.fork()


if pid == 0:
    # 子进程：负责读取
    os.close(write_fd)

    print("子进程：等待接收数据...")

    data = os.read(read_fd, 1024)

    print("子进程收到数据：", data.decode())

    os.close(read_fd)

else:
    # 父进程：负责写入
    os.close(read_fd)

    message = "Hello from parent process"

    print("父进程：发送数据")

    os.write(write_fd, message.encode())

    os.close(write_fd)

    # 等待子进程结束
    os.waitpid(pid, 0)

    print("父进程：子进程已经结束")