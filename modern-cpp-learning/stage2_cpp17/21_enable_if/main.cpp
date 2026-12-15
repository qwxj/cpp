// 21_enable_if : std::enable_if 与 SFINAE
#include <iostream>
#include <string>
#include <type_traits>
using namespace std;

// ---------- 1. 只允许整数：条件写在模板参数默认值上 ----------
template <typename T, enable_if_t<is_integral_v<T>, int> = 0>
T twice(T x) { return x * 2; }

// ---------- 2. 互斥的两个重载：条件写在返回类型上 ----------
template <typename T>
enable_if_t<is_integral_v<T>, string> describe(T) { return "整数"; }

template <typename T>
enable_if_t<is_floating_point_v<T>, string> describe(T) { return "浮点"; }

// ---------- 3. 要求有 size()？这里用简单版：只对算术类型有效 ----------
template <typename T>
auto half(T x) -> enable_if_t<is_arithmetic_v<T>, T>
{
    return x / 2;
}


// ---------- 4. C++17 的等价写法：if constexpr（推荐） ----------
template <typename T>
string describe_modern(T)
{
    if constexpr (is_integral_v<T>)  return "整数";
    else if constexpr (is_floating_point_v<T>) return "浮点";
    else return "其他";
}


int main()
{
    cout << "1 只接受整数的 twice\n";
    cout << "  twice(21)=" << twice(21) << '\n';
    // twice(2.5);   // 编译错误：2.5 的 T=double，enable_if 条件不成立，这个重载被移除

    cout << "2 互斥重载\n";
    cout << "  describe(1)=" << describe(1) << '\n';
    cout << "  describe(2.5)=" << describe(2.5) << '\n';

    cout << "3 限制为算术类型\n";
    cout << "  half(10)=" << half(10) << "  half(5.0)=" << half(5.0) << '\n';

    cout << "4 if constexpr 版本\n";
    cout << "  describe_modern(1)=" << describe_modern(1) << '\n';
    cout << "  describe_modern(2.5)=" << describe_modern(2.5) << '\n';
    cout << "  describe_modern(\"hi\")=" << describe_modern("hi") << '\n';

    cout << "\n结论：enable_if 是 C++11 的模板约束；C++17 起 if constexpr 更直观，C++20 用 concepts\n";

    
    return 0;
}
