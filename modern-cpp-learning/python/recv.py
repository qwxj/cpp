
import os

FIFO_PATH = "./my_fifo"

print("接收进程：等待发送端连接...")

fd = os.open(FIFO_PATH, os.O_RDONLY)

print("接收进程：连接成功")

while True:
    data = os.read(fd, 1024)

    if not data:
        print("接收进程：发送端已关闭")
        break

    print("收到数据：", data.decode())

os.close(fd)
