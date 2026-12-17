
from multiprocessing import shared_memory
import struct
import time

SHM_NAME = "my_shared_memory"
SHM_SIZE = 1024

# 创建共享内存
shm = shared_memory.SharedMemory(
    name=SHM_NAME,
    create=True,
    size=SHM_SIZE
)

buf = shm.buf

# 状态约定：
# 0：空闲，可以写入
# 1：数据已写入，等待读取
# 2：等待接收进程连接
# 3：发送结束
# 4：接收进程已结束

buf[0] = 2

print("写入进程：共享内存创建成功")
print("共享内存名称：", SHM_NAME)

# 等待读取进程连接
while buf[0] != 0:
    time.sleep(0.01)

# 连续写入 5 帧数据
for i in range(5):
    message = f"Frame-{i}: temperature={20 + i}"

    data = message.encode()

    # 第 1 字节之后的 4 字节存储数据长度
    struct.pack_into("I", buf, 1, len(data))

    # 从偏移量 5 开始存储实际数据
    buf[5:5 + len(data)] = data

    # 最后设置状态，通知读取进程
    buf[0] = 1

    print("写入数据：", message)

    # 等待读取进程处理完当前数据
    while buf[0] != 0:
        time.sleep(0.01)

    time.sleep(1)

# 通知读取进程结束
buf[0] = 3

while buf[0] != 4:
    time.sleep(0.01)

print("写入进程：通信结束")

del buf
shm.close()
shm.unlink()
