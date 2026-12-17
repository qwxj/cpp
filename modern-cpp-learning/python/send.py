
import os
import time

FIFO_PATH = "./my_fifo"

print("发送进程：准备连接接收端...")

fd = os.open(FIFO_PATH, os.O_WRONLY)

print("发送进程：连接成功")

for i in range(5):
    message = f"Hello from sender: {i}"

    os.write(fd, message.encode())

    print("发送数据：", message)

    time.sleep(1)

os.close(fd)

print("发送进程：退出")
