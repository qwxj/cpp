// 12_variadic : 可变参数模板
#include <iostream>
#include <string>
#include <utility>
using namespace std;

// 1. 参数包 + sizeof... 数参数个数
template <typename... Ts>
size_t count_args(Ts... args)
{
    return sizeof...(args);
}

// 2. C++17 折叠表达式：一次处理所有参数
template <typename... Ts>
void print(Ts... args)
{
    ((cout << args << ' '), ...);
    cout << endl;
}

// 3. C++11 递归展开：一次剥一个参数（理解原理用）
template <typename T>
T sum(T v) { return v; }

template <typename T, typename... Rest>
T sum(T first, Rest... rest)
{
    return first + sum(rest...);
}

// 4. 完美转发：参数原样传给下一层函数
template <typename... Ts>
void forward_all(Ts&&... args)
{
    print(std::forward<Ts>(args)...);
}

int main()
{
    cout << count_args(1, 2.5, "three") << endl;
    print(1, 2.5, "abc");
    cout << sum(1, 2, 3, 4) << endl;
    forward_all(1, "two", 3.0);
    return 0;
}
