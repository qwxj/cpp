// 20_forward : std::forward
#include <iostream>
#include <type_traits>
#include <utility>
using namespace std;


// T 是"被推导"的模板参数，T&& 才是转发引用
template <typename T>
void deduce(T&&)
{
    cout << "  T 解成 = " << (is_lvalue_reference_v<T> ? "int& 这类（带 &）" : "int 这类（值）")
         << "  | 形参 T&& 折叠后是左值引用? " << is_lvalue_reference_v<T&&>
         << "  | 带 const? " << is_const_v<remove_reference_t<T>> << '\n';
}

template <typename T>
void forward_demo(T&& x)
{
    T&& fwd = std::forward<T>(x);      // 等价于 static_cast<T&&>(x)
    cout << "  forward 之后还是左值? " << is_lvalue_reference_v<decltype(fwd)> << '\n';
}


int main()
{
    int i = 1;
    const int ci = 2;

    // ---------- 1. 转发引用的推导：左值带 &，右值不带 ----------
    cout << "1 转发引用推导\n";
    cout << "  传 int 左值:\n";
    deduce(i);                          // T = int&
    cout << "  传 int 右值:\n";
    deduce(42);                         // T = int
    cout << "  传 const int 左值:\n";
    deduce(ci);                         // T = const int&

    // ---------- 2. forward 的结果：左值进左值出，右值进右值出 ----------
    cout << "2 forward 的结果\n";
    cout << "  左值:\n";
    forward_demo(i);                    // T = int&  → forward 得到 int&
    cout << "  右值:\n";
    forward_demo(42);                   // T = int   → forward 得到 int&&


    // ---------- 3. 引用折叠的四条规则 ----------
    cout << "3 引用折叠\n";
    using LRef = int&;
    using RRef = int&&;
    cout << "  int&  + &   → int& : " << is_same_v<LRef&,  int&> << '\n';
    cout << "  int&  + &&  → int& : " << is_same_v<LRef&&, int&> << '\n';
    cout << "  int&& + &   → int& : " << is_same_v<RRef&,  int&> << '\n';
    cout << "  int&& + &&  → int&&: " << is_same_v<RRef&&, int&&> << '\n';


    // ---------- 4. move 与 forward 的区别 ----------
    cout << "4 move 与 forward\n";
    int a = 1;
    cout << "  std::move(a) 永远是右值: "
         << is_rvalue_reference_v<decltype(std::move(a))> << '\n';
    cout << "  std::forward<int&>(a) 仍是左值: "
         << is_lvalue_reference_v<decltype(std::forward<int&>(a))> << '\n';
    cout << "  std::forward<int>(a) 转成右值: "
         << is_rvalue_reference_v<decltype(std::forward<int>(a))> << '\n';

    cout << "\n结论：forward<T> 按 T 决定；move 无条件转右值\n";

    return 0;
}
