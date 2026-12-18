import os
import time
import ctypes
import struct
from multiprocessing import shared_memory

SHM_NAME = "ipc_demo_shm"
READY_NAME = b"/ipc_demo_ready"
READ_NAME = b"/ipc_demo_read"

SHM_SIZE = 256
COUNT = 5

# 加载 libc
libc = ctypes.CDLL("libc.so.6", use_errno=True)

libc.sem_open.restype = ctypes.c_void_p
libc.sem_open.argtypes = [
    ctypes.c_char_p,
    ctypes.c_int,
    ctypes.c_uint,
    ctypes.c_uint
]

libc.sem_post.argtypes = [ctypes.c_void_p]
libc.sem_wait.argtypes = [ctypes.c_void_p]
libc.sem_close.argtypes = [ctypes.c_void_p]
libc.sem_unlink.argtypes = [ctypes.c_char_p]


def open_semaphore(name, flags, mode=0, value=0):
    sem = libc.sem_open(name, flags, mode, value)

    if sem == ctypes.c_void_p(-1).value:
        err = ctypes.get_errno()
        raise OSError(err, os.strerror(err))

    return sem


def wait_sem(sem):
    while libc.sem_wait(sem) == -1:
        err = ctypes.get_errno()
        if err != 4:  # EINTR
            raise OSError(err, os.strerror(err))

def post_sem(sem):
    if libc.sem_post(sem) == -1:
        err = ctypes.get_errno()
        raise OSError(err, os.strerror(err))


def main():
    # 确保上一次实验遗留的资源已经清理
    libc.sem_unlink(READY_NAME)
    libc.sem_unlink(READ_NAME)

    try:
        old_shm = shared_memory.SharedMemory(name=SHM_NAME)
        old_shm.close()
        old_shm.unlink()
    except FileNotFoundError:
        pass

    # 创建共享内存
    shm = shared_memory.SharedMemory(
        name=SHM_NAME,
        create=True,
        size=SHM_SIZE
    )

    # 创建信号量
    ready = open_semaphore(READY_NAME, os.O_CREAT, 0o666, 0)
    read_done = open_semaphore(READ_NAME, os.O_CREAT, 0o666, 0)

    print("发送进程：初始化完成")

    try:
        for i in range(1, COUNT + 1):
            msg = f"这是第 {i} 条数据"

            data = msg.encode("utf-8")

            # 前4字节存储数据长度，后面存储数据
            struct.pack_into("I", shm.buf, 0, len(data))
            shm.buf[4:4 + len(data)] = data

            print(f"发送进程：写入数据 -> {msg}")

            # 通知接收端
            post_sem(ready)

            # 等待接收端读取完成
            wait_sem(read_done)

            print(f"发送进程：第 {i} 条数据已被读取\n")

            time.sleep(1)

    finally:
        libc.sem_close(ready)
        libc.sem_close(read_done)

        libc.sem_unlink(READY_NAME)
        libc.sem_unlink(READ_NAME)

        shm.close()
        shm.unlink()

        print("发送进程：资源清理完成")


if __name__ == "__main__":
    main()