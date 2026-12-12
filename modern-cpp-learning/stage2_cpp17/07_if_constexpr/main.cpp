// 07_if_constexpr : if constexpr
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>
using namespace std;

// ---------- 1. 按类型分类：普通 if 做不到 ----------
template <typename T>
string kind(T)
{
    if constexpr (is_integral_v<T>)              return "整数";
    else if constexpr (is_floating_point_v<T>)   return "浮点";
    else if constexpr (is_pointer_v<T>)          return "指针";
    else                                          return "其他";
}

template <typename T>
string to_str(T v)
{
    if constexpr (is_same_v<T, string>)
        return v;                 // T 不是 string 时，这行不实例化
    else
        return to_string(v);      // T 是 string 时，这行不实例化
}


// ---------- 3. 可变参数递归的终止条件 ----------
void print_all() { cout << '\n'; }

template <typename T, typename... Rest>
void print_all(T first, Rest... rest)
{
    cout << first << ' ';
    if constexpr (sizeof...(rest) > 0)   // 关键是这里：没有参数时不再递归
        print_all(rest...);
}


// ---------- 4. 注意：非模板函数里，假分支照样要语法正确 ----------
void not_template_demo()
{
    constexpr bool flag = false;
    if constexpr (flag)
    {
        // int x = "hello";   // 取消注释依然编译错误：假分支也会被检查
    }
    else
    {
        cout<<"222"<<endl;
    }
}


int main()
{
    cout << "1 按类型分类\n";
    cout << "  int     -> " << kind(1) << '\n';
    cout << "  3.14    -> " << kind(3.14) << '\n';
    string s = "hi";
    cout << "  &s      -> " << kind(&s) << '\n';
    cout << "  string  -> " << kind(s) << '\n';

    cout << "2 同一函数处理不同类型\n";
    cout << "  to_str(42)      = " << to_str(42) << '\n';
    cout << "  to_str(3.14)    = " << to_str(3.14) << '\n';
    cout << "  to_str(string)  = " << to_str(string("abc")) << '\n';

    cout << "3 可变参数递归\n";
    cout << "  ";
    print_all(1, 2.5, "three", string("four"));

    not_template_demo();

    cout << "\n结论：if constexpr 让被排除的分支根本不实例化，这是它和普通 if 的本质区别\n";

    return 0;
}
