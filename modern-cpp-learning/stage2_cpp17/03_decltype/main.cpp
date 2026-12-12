// 03_decltype : decltype 类型推导
#include <iostream>
#include <type_traits>
#include <vector>
using namespace std;


int global = 0;
int& get_ref(){return global;}
int get_val(){return global;}


// C++11 尾置返回类型：用参数表达式推返回类型
template<typename T, typename U>
auto add(T a, U b)->decltype(a+b) { return a+b;}


// 返回容器元素的原类型（这里是 int&，可写）
template<typename C>
auto first(C& c)->decltype(c[0]){return c[0];}

decltype(auto) forward_ref(int& x){return x;} // int&
auto copy_val(int& x){return x;} // int（副本）

int main()
{
    int x = 1;
    const int cx = 2;
    int& rx = x;

    // ---------- 1. decltype 保留完整类型 ----------
    cout << "1 decltype 保留完整类型\n";
    cout << "  decltype(x)  = int        " << is_same_v<decltype(x), int> << '\n';
    cout << "  decltype(cx) = const int  " << is_same_v<decltype(cx), const int> << '\n';
    cout << "  decltype(rx) = int&       " << is_same_v<decltype(rx), int&> << '\n';

    // ---------- 2. 加一层括号，结果完全不同 ----------
    cout << "2 加括号改变结果\n";
    cout << "  decltype(x)   = int       " << is_same_v<decltype(x), int> << '\n';
    cout << "  decltype((x)) = int&      " << is_same_v<decltype((x)), int&> << '\n';


    // ---------- 3. decltype(auto) 取决于初始化表达式 ----------
    decltype(auto) copy1 = x;   // decltype(x) 是 int  → 副本
    copy1 = 100;
    cout << "3 decltype(auto) 看初始化表达式\n";
    cout << "  = x   是副本，x=" << x << " copy1=" << copy1 << '\n';


    decltype(auto) ref1 = (x);  // decltype((x)) 是 int& → 引用
    ref1 = 200;
    cout << "  = (x) 是引用，x=" << x << " ref1=" << ref1 << '\n';
    x = 1;


    // ---------- 4. 函数调用表达式：不真正调用 ----------
    cout << "4 不等价于执行函数\n";
    cout << "  decltype(get_val()) = int  " << is_same_v<decltype(get_val()), int> << '\n';
    cout << "  decltype(get_ref()) = int& " << is_same_v<decltype(get_ref()), int&> << '\n';
    cout << "  （decltype 的操作数是未求值上下文，函数不会被调用）\n";


    // ---------- 5. 尾置返回类型 ----------
    cout << "5 尾置返回类型\n";
    cout << "  add(1, 2.5) = " << add(1, 2.5)
         << "  返回 double: " << is_same_v<decltype(add(1, 2.5)), double> << '\n';

    // ---------- 6. 保留容器元素的引用类型 ----------
    vector<int> v{10, 20, 30};
    cout << "6 保留元素引用类型\n";
    cout << "  decltype(v[0]) = int&  " << is_same_v<decltype(v[0]), int&> << '\n';
    first(v) = 99;              // first 返回 int&，可以直接赋值
    cout << "  first(v) = 99 后 v[0]=" << v[0] << '\n';

    // ---------- 7. 返回引用 vs 返回值 ----------
    int y = 5;
    decltype(auto) r1 = forward_ref(y);
    r1 = 50;
    cout << "7 返回引用与返回值的区别\n";
    cout << "  forward_ref 返回引用，改后 y=" << y << " r1=" << r1 << '\n';
    decltype(auto) r2 = copy_val(y);
    r2 = 60;
    cout << "  copy_val 返回副本，改后 y=" << y << " r2=" << r2 << '\n';

    cout << "\n结论：decltype 要类型原样，auto 只要值；decltype((x)) 多一层括号就变引用\n";

    return 0;
}
