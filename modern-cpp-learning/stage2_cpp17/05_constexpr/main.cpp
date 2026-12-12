// 05_constexpr : constexpr 常量表达式
#include <iostream>
using namespace std;

// ---------- 1. const 与 constexpr 的区别 ----------
constexpr int square(int x) { return x * x; }   // 编译期就能算，也能运行期调用

template <int N>
struct Buffer { char data[N]; };

// ---------- 2. C++14 放宽：constexpr 函数可以有循环和分支 ----------
constexpr int factorial(int n)
{
    int r = 1;
    for (int i = 2; i <= n; ++i) r *= i;
    return r;
}

// ---------- 3. constexpr 类 ----------
struct Point
{
    constexpr Point(int x, int y) : x_(x), y_(y) {}
    constexpr int sum() const { return x_ + y_; }

    int x_;
    int y_;
};

int main()
{
    // ---------- 1. const 只读 ≠ 编译期常量 ----------
    int runtime_value = 10;
    const int a = runtime_value;        // OK：只读，但值是运行期确定的
    constexpr int b = 10;               // 编译期常量

    cout << "1 const 与 constexpr\n";
    cout << "  a=" << a << "  b=" << b << '\n';
    // constexpr int c = runtime_value; // 错误：runtime_value 不是常量表达式
    Buffer<b> buf1;                     // 可以：b 是编译期常量
    cout << "  Buffer<b> 的字节数=" << sizeof(buf1) << '\n';
    // Buffer<a> buf2;                  // 错误：a 不是常量表达式


    // ---------- 2. static_assert 在编译期检查 ----------
    static_assert(square(5) == 25, "square 必须在编译期算出 25");
    static_assert(factorial(5) == 120, "5 的阶乘是 120");
    cout << "2 static_assert 全部通过（编译期验证）\n";


    // ---------- 3. 同一个 constexpr 函数，编译期与运行期都能用 ----------
    constexpr int f5 = factorial(5);    // 编译期求值
    int n = 6;                          // 运行期才知道的值
    int f6 = factorial(n);              // 运行期求值（同样能调用）
    cout << "3 编译期 f5=" << f5 << "  运行期 f6=" << f6 << '\n';


    // ---------- 4. constexpr 结果可以当模板参数 ----------
    Buffer<factorial(4)> buf2;          // 24 字节
    cout << "4 模板参数 factorial(4)=" << sizeof(buf2) << '\n';

    // ---------- 5. constexpr 对象 ----------
    constexpr Point p{3, 4};
    static_assert(p.sum() == 7, "constexpr 成员函数也能编译期算");
    cout << "5 constexpr 对象 p.sum()=" << p.sum() << '\n';

    // ---------- 6. constexpr 指针 / 字符串字面量 ----------
    constexpr const char* msg = "hello constexpr";
    constexpr int len = 16;
    cout << "6 msg=" << msg << "  len=" << len << '\n';

    // ---------- 7. 常见坑 ----------
    // constexpr 函数体里不能调用非 constexpr 函数（C++20 前），
    // 例如 iostream 相关调用一律不行：
    // constexpr void bad() { cout << "禁止"; }   // 错误

    cout << "\n结论：const 是\"只读\"，constexpr 是\"编译期已知\"；能用 constexpr 就用\n";


    return 0;
}
