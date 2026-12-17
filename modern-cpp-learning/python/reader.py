
from multiprocessing import shared_memory
import struct
import time

SHM_NAME = "my_shared_memory"

print("读取进程：等待共享内存创建...")

# 连接已经存在的共享内存
while True:
    try:
        shm = shared_memory.SharedMemory(
            name=SHM_NAME,
            create=False
        )
        break
    except FileNotFoundError:
        time.sleep(0.1)

buf = shm.buf

print("读取进程：连接共享内存成功")

# 通知写入进程：读取端已经连接
if buf[0] == 2:
    buf[0] = 0

while True:
    state = buf[0]

    if state == 1:
        # 获取数据长度
        length = struct.unpack_from("I", buf, 1)[0]

        # 读取完整数据
        data = bytes(buf[5:5 + length])

        print("读取数据：", data.decode())

        # 通知写入进程：当前数据已经读取
        buf[0] = 0

    elif state == 3:
        print("读取进程：发送端已结束")
        buf[0] = 4
        break

    else:
        time.sleep(0.01)

del buf
shm.close()
