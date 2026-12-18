
from multiprocessing import shared_memory, resource_tracker
import os
import ctypes
import struct
from multiprocessing import shared_memory

SHM_NAME = "ipc_demo_shm"

READY_NAME = b"/ipc_demo_ready"
READ_NAME = b"/ipc_demo_read"

COUNT = 5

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


def open_semaphore(name):
    # 不创建，只打开发送端创建的信号量
    sem = libc.sem_open(name, 0, 0, 0)

    if sem == ctypes.c_void_p(-1).value:
        err = ctypes.get_errno()
        raise OSError(err, os.strerror(err))

    return sem


def wait_sem(sem):
    while libc.sem_wait(sem) == -1:
        err = ctypes.get_errno()
        if err != 4:
            raise OSError(err, os.strerror(err))


def post_sem(sem):
    if libc.sem_post(sem) == -1:
        err = ctypes.get_errno()
        raise OSError(err, os.strerror(err))


def main():
    # 连接共享内存
    shm = shared_memory.SharedMemory(name=SHM_NAME)
    resource_tracker.unregister(shm._name, "shared_memory")

    # 打开两个信号量
    ready = open_semaphore(READY_NAME)
    read_done = open_semaphore(READ_NAME)

    print("接收进程：初始化完成，等待数据")

    try:
        for i in range(1, COUNT + 1):
            # 等待发送端通知
            wait_sem(ready)

            # 读取共享内存中的数据
            length = struct.unpack_from("I", shm.buf, 0)[0]

            data = bytes(shm.buf[4:4 + length])
            msg = data.decode("utf-8")

            print(f"接收进程：收到数据 -> {msg}")

            # 告诉发送端：已经读取完成
            post_sem(read_done)

    finally:
        libc.sem_close(ready)
        libc.sem_close(read_done)
        shm.close()

        print("接收进程：退出")


if __name__ == "__main__":
    main()
