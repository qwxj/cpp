// 02_auto : auto 类型推导
// 规则和模板参数推导完全一致：丢引用、丢顶层 const、数组/函数退化
#include <iostream>
#include <type_traits>
#include <vector>
using namespace std;

int func(int x) { return x + 1; }

auto return_deduce() { return 42; }        // C++14：函数返回类型推导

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

    // ---------------- 3. 数组和函数会退化 ----------------
    int arr[3] = {1, 2, 3};
    auto a9 = arr;        // int*        —— 退化成指针
    auto& a10 = arr;      // int(&)[3]   —— 引用才保留数组类型
    auto fp = func;       // int(*)(int) —— 函数退化成函数指针

    cout << "3 数组 / 函数退化\n";
    cout << "  a9  = int*          " << is_same_v<decltype(a9), int*> << '\n';
    cout << "  a10 = int(&)[3]     " << is_same_v<decltype(a10), int(&)[3]> << '\n';
    cout << "  fp  = int(*)(int)   " << is_same_v<decltype(fp), int(*)(int)> << '\n';

    // ---------------- 4. 花括号初始化的特殊规则 ----------------
    auto il = {1, 2, 3};  // std::initializer_list<int>
    auto one{1};          // int（C++17 起，单元素花括号不再推成 initializer_list）

    cout << "4 花括号初始化\n";
    cout << "  il  = initializer_list<int> "
         << is_same_v<decltype(il), initializer_list<int>> << '\n';
    cout << "  one = int                   " << is_same_v<decltype(one), int> << '\n';

    // ---------------- 5. 范围 for 里的 auto ----------------
    vector<int> v{1, 2, 3};
    for (auto e : v) e *= 2;          // 改的是副本，v 不变
    cout << "5 范围 for\n  auto  遍历后: ";
    for (auto e : v) cout << e << ' ';
    for (auto& e : v) e *= 2;         // auto& 才能改原元素
    cout << "\n  auto& 遍历后: ";
    for (auto e : v) cout << e << ' ';
    cout << '\n';

    // ---------------- 6. 代理对象陷阱 ----------------
    vector<bool> vb{true, false, true};
    auto b = vb[0];                   // 不是 bool！是 vector<bool>::reference
    bool real = vb[0];                // 显式写 bool 才会真正转换
    cout << "6 vector<bool> 的代理对象\n";
    cout << "  auto 得到 bool 吗      " << is_same_v<decltype(b), bool>
         << "   <- 0 表示拿到的是代理对象\n";
    cout << "  显式 bool 得到 bool 吗 " << is_same_v<decltype(real), bool> << '\n';
    cout << "  代理对象打印仍然正常:   " << b << '\n';

    // ---------------- 7. 返回类型推导（C++14） ----------------
    cout << "7 返回类型推导\n";
    cout << "  return_deduce() = int " << is_same_v<decltype(return_deduce()), int>
         << " 值=" << return_deduce() << '\n';

    // ---------------- 8. 泛型 lambda ----------------
    auto add = [](auto a, auto b) { return a + b; };
    cout << "8 泛型 lambda\n";
    cout << "  add(1,2)=" << add(1, 2) << "  add(1.5,2.5)=" << add(1.5, 2.5) << '\n';

    cout << "\n结论：auto 只保留\"值\"，想要引用/const 必须自己写 auto& / const auto&\n";
    return 0;
}
