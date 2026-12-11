// 02_auto : auto 类型推导
// 规则和模板参数推导完全一致：丢引用、丢顶层 const、数组/函数退化
#include <iostream>
#include <type_traits>
using namespace std;

int main()
{
    // ---------------- 1. 基本推导：丢引用、丢顶层 const ----------------
    int x = 0;
    const int cx = 7;
    int& rx = x;

    auto a1 = x;          // int
    auto a2 = cx;         // int      —— 顶层 const 丢掉
    auto a3 = rx;         // int      —— 引用丢掉
    auto& a4 = rx;        // int&     —— 写成 auto& 才保留引用
    const auto& a5 = x;   // const int&
    auto&& a6 = x;        // int&     —— 引用折叠：左值推成 int&

    cout << "1 基本推导\n";
    cout << "  a1 = int            " << is_same_v<decltype(a1), int> << '\n';
    cout << "  a2 = int (const 丢) " << is_same_v<decltype(a2), int> << '\n';
    cout << "  a3 = int (引用丢)   " << is_same_v<decltype(a3), int> << '\n';
    cout << "  a4 = int&           " << is_same_v<decltype(a4), int&> << '\n';
    cout << "  a5 = const int&     " << is_same_v<decltype(a5), const int&> << '\n';
    cout << "  a6 = int&           " << is_same_v<decltype(a6), int&> << '\n';

    // ---------------- 2. 引用形式下 const 会保留 ----------------
    const auto a7 = x;    // const int
    auto& a8 = cx;        // const int&（引用推导不丢 const）

    cout << "2 引用形式保留 const\n";
    cout << "  a7 = const int     " << is_same_v<decltype(a7), const int> << '\n';
    cout << "  a8 = const int&    " << is_same_v<decltype(a8), const int&> << '\n';

    cout << "\n结论：auto 只保留\"值\"，想要引用/const 必须自己写 auto& / const auto&\n";
    return 0;
}
