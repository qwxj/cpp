// 17_function : std::function
#include <functional>
#include <iostream>
#include <map>
#include <string>
using namespace std;

// 普通函数、仿函数都能填进 std::function
int add_one(int x) { return x + 1; }

struct Multiplier
{
    int k;
    int operator()(int x) const { return x * k; }
};


class Button
{
public:
    int clicks = 0;
    void click() { ++clicks; }
};


int main()
{
    // ---------- 1. 装各种可调用对象：只看签名，不看类型 ----------
    cout << "1 装不同来源\n";
    function<int(int)> f;

    f = add_one;                        // 函数指针
    cout << "  函数指针: " << f(10) << '\n';

    f = [](int x) { return x * x; };    // lambda
    cout << "  lambda:   " << f(10) << '\n';

    f = Multiplier{3};                  // 有状态仿函数
    cout << "  仿函数:   " << f(10) << '\n';

    // 捕获局部变量的 lambda 也能存
    int base = 100;
    f = [base](int x) { return base + x; };
    cout << "  捕获 lambda: " << f(10) << '\n';

    // ---------- 2. 判空与调用空函数 ----------
    cout << "2 判空\n";
    function<void()> empty_fn;
    cout << "  空 function 转 bool: " << static_cast<bool>(empty_fn) << '\n';

    try
    {
        empty_fn();                     // 空调用抛 bad_function_call
    }
    catch (const bad_function_call& e)
    {
        cout << "  空调用异常: " << e.what() << '\n';
    }

    // ---------- 3. 回调表：工程里最常见的用法 ----------
    cout << "3 回调表\n";
    map<string, function<void(const string&)>> handlers;
    handlers["hello"] = [](const string& who) { cout << "  hello, " << who << '\n'; };
    handlers["bye"]   = [](const string& who) { cout << "  bye, " << who << '\n'; };

    handlers["hello"]("world");
    handlers["bye"]("world");

    // ---------- 4. 成员函数：用 lambda 包，或用 mem_fn ----------
    cout << "4 成员函数\n";
    Button btn;
    function<void()> click = [&btn] { btn.click(); };
    click();
    click();
    cout << "  btn.clicks=" << btn.clicks << '\n';


    // ---------- 5. 递归 lambda：必须先声明 std::function 再赋值 ----------
    cout << "5 递归 lambda\n";
    function<int(int)> fact;
    fact = [&fact](int n) -> int
    {
        return n <= 1 ? 1 : n * fact(n - 1);
    };
    cout << "  5! = " << fact(5) << '\n';

    // ---------- 6. 访问被包装的对象（少用，调试用） ----------
    cout << "6 查看内部类型\n";
    cout << "  target_type 是 lambda 吗: "
         << (function<int(int)>([](int){ return 0; }).target_type() != typeid(void)) << '\n';

    // ---------- 7. 开销 ----------
    cout << "7 开销\n";
    cout << "  sizeof(function<int(int)>)=" << sizeof(function<int(int)>) << '\n';
    cout << "  （内部类型擦除 + 间接调用，通常无法内联；热路径优先用模板或 auto）\n";

    cout << "\n结论：std::function = 固定签名的\"可调用对象容器\"，用于回调/多态函数，热路径慎用\n";
    
    return 0;
}
