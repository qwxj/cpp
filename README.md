# cpp

C++ 学习代码，第一阶段（C++ 核心）25 个主题。每个主题一个目录，目录里一个 `main.cpp` + 一个 `CMakeLists.txt`，跑起来看输出即可。

## 编译运行

```bash
cd modern-cpp-learning
cmake -S . -B build
cmake --build build -j
./build/stage1_core/07-lambda/lambda        # 产物在 build/stage1_core/<目录>/<目标名>
```

只编一个：`cmake --build build --target lambda`

## 文件说明

### modern-cpp-learning/

| 文件 | 内容 |
|---|---|
| `CMakeLists.txt` | 根构建脚本：C++17、`-Wall -Wextra -Wpedantic`、Debug |
| `README.md` | 各主题要点笔记 + 每份代码的预期输出 |
| `stage1_core/CMakeLists.txt` | 逐个 `add_subdirectory`，新主题目录在这里登记 |
| `stage2_cpp17/` | 第二阶段（C++11/14/17 特性）预留，暂空 |
| `projects/` | 综合小项目预留，暂空 |

### stage1_core/（第一阶段 01-25）

| 文件 | 内容 |
|---|---|
| `01_memory_model/main.cpp` | 四种存储期：全局、栈、静态、堆；`new`/`delete` 基本用法，打印各自的存活范围 |
| `04_move_semantics/main.cpp` | 自写 `Buffer` 类：普通构造、拷贝构造、移动构造，观察深拷贝开销与 `std::move` 后源对象被置空 |
| `05_smart_pointer/main.cpp` | `unique_ptr` 的创建、以 `const&` 传参、`std::move` 转移所有权、`reset` 释放 |
| `06_robot_data/main.cpp` | 机器人传感器数据场景：`shared_ptr` 发布数据，靠构造/析构打印观察引用计数与释放时机 |
| `07-lambda/main.cpp` | lambda 五种捕获、`mutable`、初始化捕获搬移 move-only 对象、泛型 lambda、喂给 STL 算法、`std::function` 回调表 |
| `08_functor/main.cpp` | 函数对象：重载 `operator()`、有状态仿函数、标准仿函数（`plus`/`greater`/`less`）、比较器，与 lambda 等价对照 |
| `09_template/main.cpp` | 函数模板：类型推导、显式指定实参、多类型参数、非类型参数 `int N`、默认模板参数 |
| `10_class_template/main.cpp` | 类模板 `Stack<T>`、成员函数类外定义、成员函数模板、C++17 CTAD |
| `11_specialization/main.cpp` | 模板全特化、指针与 `pair` 的偏特化、函数模板全特化、匹配优先级 |
| `12_variadic/main.cpp` | 可变参数模板：`sizeof...`、C++17 折叠表达式、C++11 递归展开、`std::forward` 完美转发 |
| `13_exception/main.cpp` | 异常：`throw`/`try`/`catch`、自定义异常重写 `what()`、多 catch 的匹配顺序、栈展开时的析构 |
| `14_raii/main.cpp` | RAII：文件句柄封装、通用 `ScopeGuard`、`unique_ptr` 管理数组，验证异常路径下析构仍执行 |
| `15_containers/main.cpp` | 序列容器：`vector`/`deque`/`list` 的增删查改、`reserve`、`emplace_back`、选型建议 |
| `16_associative/main.cpp` | 关联容器：`map`/`unordered_map`/`set`，`[]` 查询会插入的坑、`find` 用法、哈希表遍历无序 |
| `17_ringbuffer/main.cpp` | 自写 `RingBuffer<T, N>`：定长数组、`head`/`tail`/`size`、自定义迭代器支持 range-for |
| `18_iterator/main.cpp` | 迭代器与失效：正向/反向/范围 for、`vector` 扩容后指针失效、遍历中 `erase` 的正确写法、`map` 两种删除 |
| `19_thread/main.cpp` | `std::thread`：创建、`join`、`joinable`、按值传参、`std::ref` 传引用、多线程分段求和 |
| `20_mutex/main.cpp` | `mutex`/`lock_guard`/`unique_lock`：数据竞争丢更新、加锁后的确定结果、`defer_lock`/`adopt_lock`、`std::lock` 防死锁 |
| `21_condition_variable/main.cpp` | 条件变量：`wait` 带谓词、生产者和消费者的队列实现、虚假唤醒与丢失唤醒的处理 |
| `22_atomic/main.cpp` | `atomic<int>`：原子自增、`load`/`store`/`fetch_add`/`fetch_sub`、CAS `compare_exchange_weak` |
| `23_memory_order/main.cpp` | 内存序：`relaxed` 纯计数、`release`/`acquire` 发布订阅传递非原子数据、默认 `seq_cst` |
| `24_producer_consumer/main.cpp` | 线程安全队列 `ThreadSafeQueue<T>`：`mutex` + 条件变量、`close()` 关闭语义、多消费者 |
| `25_thread_pool/main.cpp` | 固定大小线程池：任务队列 + `packaged_task` + `future` 取结果、`submit` 转发任意可调用对象、优雅关闭 |
| `26_boost_lockfree/main.cpp` | Boost.Lockfree 用法：`spsc_queue` 单生产者单消费者、`queue` 多生产者多消费者、`consume_all` 批量清空、`stack` 无锁栈 |

### linux-network-learning/（Linux 网络编程）

Linux 下 socket 与 I/O 多路复用的学习代码，位于 `modern-cpp-learning/linux-network-learning/`，由 `modern-cpp-learning/CMakeLists.txt` 里的 `add_subdirectory(linux-network-learning)` 接入。

| 文件 | 内容 |
|---|---|
| `CMakeLists.txt` | 构建脚本：C++17、`-Wall -Wextra -O0 -g`；已登记 12 个可执行目标：`tcp_server`、`tcp_client`、`select_demo`、`poll_demo`、`epoll_server`、`epoll_server_et`、`nonblocking_demo`、`epollout_demo`、`epoll_send_buffer`、`epoll_mod_demo`、`epoll_et`、`epoll_lt` |
| `01_socket/tcp_protocol.h` | 应用层消息协议：`send_all`/`recv_all` 循环收发、处理 EINTR 与短读写；`send_message`/`recv_message` 用 4 字节大端长度头 + 消息体，解决 TCP 粘包/半包，并限制最大长度防越界 |
| `01_socket/tcp_server.cpp` | 阻塞式 TCP 服务端：socket → bind(8080) → listen(5) → accept 循环；每个连接循环 `recv_message`，收到后回 `"Server received"` |
| `01_socket/tcp_client.cpp` | TCP 客户端：connect 127.0.0.1:8080，依次发送 `temperature=25`、`humidity=60`，并读取服务端响应 |
| `01_socket/udp_demo.cpp` | 空文件（待写） |
| `02_io_multiplexing/select_demo.cpp` | select 多路复用：`FD_ZERO`/`FD_SET`/`select` 管理监听 socket 与客户端；客户端存 `clients[FD_SETSIZE]`，fd 超过 FD_SETSIZE 会拒绝 |
| `02_io_multiplexing/poll_demo.cpp` | poll 多路复用：`pollfd` 数组动态增删，处理 POLLIN 与异常事件，断开后从数组删除 |
| `02_io_multiplexing/epoll_server.cpp` | epoll 水平触发（LT）：`epoll_create1`/`epoll_ctl`/`epoll_wait`；监听 socket 与客户端都注册 EPOLLIN，客户端带 EPOLLIN 与 EPOLLRDHUP，并处理 EPOLLERR/EPOLLHUP/EPOLLRDHUP |
| `02_io_multiplexing/epoll_server_et.cpp` | epoll 边缘触发（ET）：`set_nonblocking` 把 socket 设为非阻塞，监听 socket 用 EPOLLIN 与 EPOLLET 并在 accept 循环里读到 EAGAIN，客户端同样 ET 循环 recv |
| `03_epoll_modes/nonblocking_demo.cpp` | 非阻塞 socket：`fcntl` + `O_NONBLOCK` 设置服务端/客户端 socket，无数据可读时 `recv` 立即返回 `EAGAIN`/`EWOULDBLOCK` 而不是阻塞 |
| `03_epoll_modes/epollout_demo.cpp` | 注册 `EPOLLOUT \| EPOLLET` 观察可写事件何时触发，触发一次后 `EPOLL_CTL_DEL` 移除，避免可写事件反复打印 |
| `03_epoll_modes/epoll_send_buffer.cpp` | 非阻塞发送与内核发送缓冲区：`send` 返回 `EAGAIN` 说明内核发送缓冲区已满，注册 `EPOLLOUT` 等可写后再继续发，全部发完移除注册 |
| `03_epoll_modes/epoll_mod_demo.cpp` | 用 `epoll_ctl(EPOLL_CTL_MOD)` 动态修改关注事件：有数据待发时加上 `EPOLLOUT`，发送完成去掉 `EPOLLOUT`；配合非阻塞 `accept4` 与 ET 事件循环 |
| `03_epoll_modes/epoll_lt.cpp` | epoll 水平触发（LT）对比示例：监听与客户端都只注册 `EPOLLIN`，每次事件读一次，若还有数据内核会继续触发 |
| `03_epoll_modes/epoll_et.cpp` | epoll 边缘触发（ET）对比示例：注册 `EPOLLIN \| EPOLLET`，非阻塞 `accept4` 循环，`recv` 循环读直到 `EAGAIN` 才结束本次事件处理 |
| `04_event_notification/eventfd_demo.cpp`、`timerfd_demo.cpp`、`signal_demo.cpp` | 空文件（待写） |
| `05_tcp_epoll_server/main.cpp`、`server.cpp`、`server.h` | 空文件（待写） |

编译运行（需要 Linux 环境）：

```bash
cd modern-cpp-learning
cmake -S . -B build
cmake --build build --target tcp_server tcp_client select_demo poll_demo epoll_server epoll_server_et -j
./build/linux-network-learning/tcp_server      # 另开终端运行 ./build/linux-network-learning/tcp_client
./build/linux-network-learning/select_demo     # 其余同理
```

#### 学习要点：LT / ET 与 I/O 多路复用

- **epoll 水平触发（LT）**：读一次，如果还有数据没读完，事件会再次触发，程序下次循环再读。
- **epoll 边缘触发（ET）**：事件只在状态变化时触发一次，需要自己在一次事件处理中循环读，直到把内核里的数据读空（读到 `EAGAIN`）才退出当前事件处理。
- **ET 必须配非阻塞 I/O**：循环读时最后必然遇到“没有数据可读”，若是阻塞 I/O，读操作会卡住，导致当前线程阻塞在事件处理里。
- **select / poll / epoll 的区别**：
  - 三者都是“注册关注的 fd，事件就绪时唤醒”。
  - `select` 传入关注的 fd 集合（`fd_set`），每次调用要把集合从用户态拷入内核，受 `FD_SETSIZE` 限制；返回后还要遍历所有 fd 逐个检查。
  - `poll` 用 `pollfd` 数组管理 fd 集合，没有 `FD_SETSIZE` 限制，但同样每次全量传入并遍历。
  - `epoll` 把 fd 一次性注册进内核的 epoll 实例，事件触发时 `epoll_wait` 只返回就绪的 fd 和事件，无需遍历全部连接，因此连接数多时效率更高。

### modern-cpp-learning/python/（Python 进程间通信）

用 Python 练习 Linux 进程间通信（IPC），不参与 CMake 构建，直接用 `python3` 运行。

| 文件 | 内容 |
|---|---|
| `pipe_demo.py` | 匿名管道：`os.pipe()` + `os.fork()`，子进程从读端取数据，父进程往写端写 `Hello from parent process`，最后 `waitpid` 等子进程结束 |
| `send.py`、`recv.py` | 命名管道（FIFO）：使用当前目录下的 `./my_fifo`；`send.py` 以 `O_WRONLY` 打开，连续发 5 条 `Hello from sender: i`（间隔 1 秒）；`recv.py` 以 `O_RDONLY` 打开循环读，读到空数据表示发送端关闭。FIFO 文件需先用 `mkfifo my_fifo` 创建 |
| `writer.py`、`reader.py` | 共享内存（`multiprocessing.shared_memory`，名字 `my_shared_memory`，1024 字节）：第 0 字节是状态机（0 空闲 / 1 数据就绪 / 2 等待接收端连接 / 3 发送结束），第 1~4 字节用 `struct` 的 `I` 存数据长度，第 5 字节起是数据正文；writer 连续写 5 帧 `Frame-i: temperature=...` 并等 reader 把状态清 0，结束时置 3 并等 4，最后 `close` + `unlink` |
| `03_semaphore/sender.py`、`receiver.py` | 共享内存 `ipc_demo_shm`（256 字节，前 4 字节长度 + UTF-8 数据）配合 POSIX 命名信号量同步：通过 `ctypes` 调 `libc.so.6` 的 `sem_open`/`sem_wait`/`sem_post`/`sem_close`/`sem_unlink`，用 `/ipc_demo_ready`、`/ipc_demo_read` 两个信号量完成“写一条→等读一条”的握手；sender 负责创建与清理，`sem_wait` 循环处理 EINTR；sender 连续发 5 条 `这是第 i 条数据` |

运行方式：

```bash
cd modern-cpp-learning/python

python3 pipe_demo.py

# 命名管道（终端 A 跑 recv，终端 B 跑 send）
mkfifo my_fifo
python3 recv.py
python3 send.py
rm -f my_fifo

# 共享内存（终端 A 跑 reader，终端 B 跑 writer）
python3 reader.py
python3 writer.py

# 共享内存 + 信号量（先起 sender，它会创建共享内存和信号量；再起 receiver）
python3 03_semaphore/sender.py
python3 03_semaphore/receiver.py
```
