# modern-cpp-learning

C++ 学习仓库（Ubuntu 22.04 / g++ 11.4 / cmake 3.22）。
每个主题一个目录：`main.cpp` + `CMakeLists.txt`，编译后跟本文的“预期输出”对照。

## 目录结构

```
modern-cpp-learning/
├── CMakeLists.txt          # 根：C++17、-Wall -Wextra -Wpedantic、Debug
├── stage1_core/            # 第一阶段：C++ 核心进阶
│   ├── 01_memory_model … 11_specialization   # 已完成
│   ├── 12_variadic … 25_thread_pool          # 待学
│   └── CMakeLists.txt      # 逐个 add_subdirectory
├── stage2_cpp17/           # 第二阶段：C++11/14/17 特性（待开始）
├── projects/               # 综合小项目
└── build/                  # 构建目录，已被 .gitignore 忽略
```

## 怎么编译

```bash
cmake -S . -B build          # 第一次
cmake --build build -j       # 之后每次
```

产物在 `build/stage1_core/<目录>/<目标名>`，例如：

```bash
./build/stage1_core/07-lambda/lambda
./build/stage1_core/11_specialization/specialization
```

只重编某一个：

```bash
cmake --build build --target lambda
```

加 sanitizer（查越界、悬垂引用、泄漏）：

```bash
cmake -S . -B build-asan -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -g -O0"
cmake --build build-asan -j
```

并发章节查数据竞争时单独用 TSan（与 ASan 不能同时开）：

```bash
cmake -S . -B build-tsan -DCMAKE_CXX_FLAGS="-fsanitize=thread -g -O0"
```

## 主题表

| 目录 | 目标名 | 主题 | 状态 |
|---|---|---|---|
| 01_memory_model | memory_model | 对象生命周期与内存模型 | 完成 |
| 02_object_lifetime | — | 生命周期细节（空） | 待补 |
| 03_copy_control | — | 拷贝控制（空） | 待补 |
| 04_move_semantics | move_semantics | 移动语义与 std::move | 完成 |
| 05_smart_pointer | smart_pointer | unique_ptr/shared_ptr/weak_ptr | 完成 |
| 06_robot_data | robot_data | 综合练习 | 完成 |
| 07-lambda | lambda | Lambda 表达式 | 完成 |
| 08_functor | functor | 函数对象 | 完成 |
| 09_template | template | 模板基础 | 完成 |
| 10_class_template | class_template | 类模板 | 完成 |
| 11_specialization | specialization | 模板特化 | 完成 |
| 12_variadic | variadic | 可变参数模板 | 待学 |
| 13_exception | exception | 异常处理 | 待学 |
| 14_raii | raii | RAII | 待学 |
| 15_containers | containers | vector/deque/list | 待学 |
| 16_associative | associative | map/unordered_map | 待学 |
| 17_ringbuffer | ringbuffer | 环形缓冲区 | 待学 |
| 18_iterator | iterator | 迭代器与失效 | 待学 |
| 19_thread | thread_basic | thread | 待学 |
| 20_mutex | mutex_demo | mutex/lock_guard/unique_lock | 待学 |
| 21_condition_variable | condvar | 条件变量 | 待学 |
| 22_atomic | atomic_demo | atomic | 待学 |
| 23_memory_order | memory_order | 内存序 | 待学 |
| 24_producer_consumer | producer_consumer | 生产者消费者 | 待学 |
| 25_thread_pool | thread_pool | 线程池 | 待学 |

## 07 Lambda

- 捕获 5 种写法：`[]`、`[=]`、`[&]`、`[x]`、`[&x]`，可混用 `[=, &x]`
- `[=]` 是**创建闭包那一刻的拷贝**，之后外部变量变化不影响它
- `mutable` 只让值捕获的副本可改，改不到外部变量
- `[q = std::move(p)]` 是 move-only 对象进闭包的唯一方式
- `[](auto x)` 是泛型 lambda，它的 `operator()` 是模板
- `std::function<int(int)> f = lambda;` 把闭包存起来当回调（类型擦除）

预期输出：

```
11 1 1 20
2 101
123
7 1
6 abab
5 4 3 1 1
3
42
```

## 08 函数对象

- 函数对象 = 重载了 `operator()` 的类，`sq(5)` 即 `sq.operator()(5)`
- 状态放成员变量，相当于 lambda 的捕获
- 标准仿函数：`plus<int>`、`minus<int>`、`greater<int>`、`less<int>`
- 传给算法时按值拷贝，要改原对象得用 `std::ref(x)`
- 和 lambda 可互换；无捕获的 lambda `sizeof` 是 1

预期输出：

```
25 15
36
5 0 1
5 4 3 1 1
14
3
```

## 09 模板基础

- `template <typename T>` + 实参推导；两个参数类型不一致会推导失败
- 显式指定：`mymax<double>(3, 5.5)`
- 非类型参数 `template <typename T, int N>`，`N` 必须是编译期常量
- 默认参数 `template <typename T = int>`，`Box<>` 表示全用默认
- 模板定义一般放头文件，否则链接时找不到实例化

预期输出：

```
5
5.5
b
3.5
abcd
4 7
42 hi
```

## 10 类模板

- `Stack<int>` 和 `Stack<string>` 是两个独立的类
- 成员函数“用到才实例化”
- 类外定义成员函数要重复 `template <typename T>`，类名写 `Box2<T>`
- 成员函数模板与类模板参数是两套
- CTAD（C++17）：有构造函数才能推导 `Pair2 p{1, 2}`

预期输出：

```
3 2
hello
caught: empty
7
3
3
```

## 11 模板特化

- 全特化 `template <> struct Traits<int>`：写死一个类型
- 偏特化 `template <typename T> struct Traits<T*>`：约束一类类型
- 优先级：全特化 > 偏特化 > 主模板
- 函数模板只能全特化，不能偏特化，需要“一类”行为就改用重载
- 实际用途：`std::hash<MyType>` 特化、类型萃取

预期输出：

```
unknown
int
pointer
pair
int spec
generic
generic
```

## 12 可变参数模板

- `typename... Ts` 是参数包，`Ts...` 在函数参数位置展开
- `sizeof...(args)` 在编译期得到参数个数
- C++17 折叠表达式：`(expr, ...)` 对每个参数执行一次，逗号折叠最常用
- C++11 写法是递归：`sum(first, rest...)` 一次剥掉一个参数，到底用单个参数的重载收尾
- `std::forward<Ts>(args)...` 是完美转发，`emplace_back`、`make_shared` 都靠它把参数原样交给构造函数
- 包展开的三个位置：函数实参、模板实参、初始化列表；展开时 `...` 写在包名后面

预期输出：

```
3
1 2.5 abc 
10
1 two 3 
```
## 进度

- [x] 01-06 内存模型、移动语义、智能指针
- [x] 07 Lambda
- [x] 08 函数对象
- [x] 09 模板基础
- [x] 10 类模板
- [x] 11 模板特化
- [x] 12 可变参数模板
- [ ] 13 异常
- [ ] 14 RAII
- [ ] 15/16 STL 容器
- [ ] 17 环形缓冲区
- [ ] 18 迭代器失效
- [ ] 19 thread
- [ ] 20 mutex
- [ ] 21 条件变量
- [ ] 22/23 atomic 与内存序
- [ ] 24/25 生产者消费者、线程池
- [ ] 第二阶段 C++11/14/17 特性
