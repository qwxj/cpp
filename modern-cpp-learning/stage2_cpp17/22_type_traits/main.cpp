// 22_type_traits : 类型萃取 Type Traits
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
using namespace std;


// ---------- 手写一个 trait：is_pointer，主模板 false + 指针偏特化 true ----------
template <typename T>
struct is_pointer_impl : false_type {};


template<typename T>
struct is_pointer_impl<T*>:true_type{};


// ---------- C++17 检测惯用法：void_t + SFINAE 查“有没有 size()” ----------
template <typename T, typename = void>
struct has_size : false_type {};

template <typename T>
struct has_size<T, void_t<decltype(declval<T>().size())>> : true_type {};

// ---------- 用 traits 做分发：取元素的类型，而不是 T&& 的引用类型 ----------
template <typename T>
string kind_of(T&&)
{
    using Raw = decay_t<T>;        // 去掉引用、const、数组退化
    if constexpr (is_pointer_v<Raw>) return "指针";
    else if constexpr (is_integral_v<Raw>) return "整数";
    else return "其他";
}


int main()
{
    // ---------- 1. 查询：返回 bool 的编译期常量 ----------
    cout << "1 查询 traits\n";
    cout << "  is_integral_v<int>    = " << is_integral_v<int> << '\n';
    cout << "  is_integral_v<double> = " << is_integral_v<double> << '\n';
    cout << "  is_same_v<int,int>    = " << is_same_v<int, int> << '\n';
    cout << "  is_same_v<int,long>   = " << is_same_v<int, long> << '\n';
    cout << "  is_pointer_v<int*>    = " << is_pointer_v<int*> << '\n';
    cout << "  is_reference_v<int&>  = " << is_reference_v<int&> << '\n';
    cout << "  is_const_v<const int> = " << is_const_v<const int> << '\n';
    cout << "  is_arithmetic_v<string> = " << is_arithmetic_v<string> << '\n';
    cout << "  is_convertible_v<int,double> = " << is_convertible_v<int, double> << '\n';

    // ---------- 2. 变换：产出一个新类型 ----------
    cout << "2 变换 traits\n";
    cout << "  remove_reference_t<int&> 是 int : "
         << is_same_v<remove_reference_t<int&>, int> << '\n';
    cout << "  remove_const_t<const int> 是 int : "
         << is_same_v<remove_const_t<const int>, int> << '\n';
    cout << "  add_pointer_t<int> 是 int* : "
         << is_same_v<add_pointer_t<int>, int*> << '\n';
    cout << "  decay_t<const int&> 是 int : "
         << is_same_v<decay_t<const int&>, int> << '\n';
    cout << "  decay_t<int[3]> 是 int* : "
         << is_same_v<decay_t<int[3]>, int*> << '\n';

    using Sel = conditional_t<is_integral_v<double>, string, double>;
    cout << "  conditional_t<false, string, double> 是 double : "
         << is_same_v<Sel, double> << '\n';

    // ---------- 3. 手写 trait：本质就是偏特化 ----------
    cout << "3 手写 is_pointer_impl\n";
    cout << "  int* 是: " << is_pointer_impl<int*>::value << '\n';
    cout << "  int  是: " << is_pointer_impl<int>::value << '\n';
    cout << "  与标准库一致: "
         << (is_pointer_impl<int*>::value == is_pointer_v<int*>) << '\n';

    // ---------- 4. 检测能力：有没有 size() ----------
    cout << "4 void_t 检测成员\n";
    cout << "  vector<int> 有 size(): " << has_size<vector<int>>::value << '\n';
    cout << "  string 有 size():      " << has_size<string>::value << '\n';
    cout << "  int 有 size():         " << has_size<int>::value << '\n';

    // ---------- 5. 配合 if constexpr：先 decay 再判断 ----------
    cout << "5 decay + if constexpr\n";
    int x = 1;
    int* p = &x;
    cout << "  kind_of(x)   = " << kind_of(x) << '\n';
    cout << "  kind_of(&x)  = " << kind_of(&x) << '\n';
    cout << "  kind_of(\"hi\")= " << kind_of("hi") << '\n';

    cout << "\n结论：traits 就是“主模板 + 偏特化”，把类型信息变成编译期常量\n";
    return 0;
    
}
