// 09_optional : std::optional
#include <iostream>
#include <optional>
#include <string>
using namespace std;

// ---------- 1. 返回值可能不存在：用 optional 表达"没有值" ----------
optional<int> divide(int a, int b)
{
    if (b == 0) return nullopt;      // 明确表示"没有结果"
    return a / b;
}

optional<string> find_user(int id)
{
    if (id == 1) return string("alice");
    return nullopt;
}

struct Config
{
    string host;
    optional<int> port;              // 可选字段：没配置就没有值
};

int main()
{
    // ---------- 1. 有值与无值 ----------
    cout << "1 基本用法\n";
    auto r1 = divide(10, 2);
    auto r2 = divide(1, 0);

    cout << "  divide(10,2) 有值? " << r1.has_value() << "  值=" << *r1 << '\n';
    cout << "  divide(1,0)  有值? " << r2.has_value() << '\n';

    // ---------- 2. 三种取值方式 ----------
    cout << "2 取值方式\n";
    if (r1) cout << "  if (r1) 判空后取: " << *r1 << '\n';
    cout << "  r2.value_or(0) = " << r2.value_or(0) << '\n';
    try
    {
        int v = r2.value();          // 无值时抛 bad_optional_access
        cout << "  这行不会执行: " << v << '\n';
    }
    catch (const bad_optional_access& e)
    {
        cout << "  r2.value() 抛异常: " << e.what() << '\n';
    }


     // ---------- 3. 修改与重置 ----------
    cout << "3 修改与重置\n";
    optional<int> opt = 42;
    cout << "  初始: " << *opt << '\n';
    opt = 7;                         // 重新赋值
    cout << "  赋值后: " << *opt << '\n';
    opt.reset();                     // 清空
    cout << "  reset 后 has_value: " << opt.has_value() << '\n';
    opt.emplace(99);                 // 原地构造
    cout << "  emplace(99) 后: " << *opt << '\n';

    // ---------- 4. 开销：值内联存储，不涉及堆分配 ----------
    cout << "4 内存开销\n";
    cout << "  sizeof(int)=" << sizeof(int)
         << "  sizeof(optional<int>)=" << sizeof(optional<int>) << '\n';
    cout << "  sizeof(string)=" << sizeof(string)
         << "  sizeof(optional<string>)=" << sizeof(optional<string>) << '\n';

    // ---------- 5. 可选成员（配置项场景） ----------
    cout << "5 可选成员\n";
    Config c1{"127.0.0.1", 8080};
    Config c2{"0.0.0.0", nullopt};

    cout << "  c1.port 有值? " << c1.port.has_value()
         << "  端口=" << c1.port.value_or(80) << '\n';
    cout << "  c2.port 有值? " << c2.port.has_value()
         << "  端口=" << c2.port.value_or(80) << " (用默认值)\n";

    // ---------- 6. 查询函数返回 optional ----------
    cout << "6 查询场景\n";
    if (auto name = find_user(1)) cout << "  用户 1: " << *name << '\n';
    if (auto name = find_user(2)) cout << "  用户 2: " << *name << '\n';
    else                          cout << "  用户 2: 不存在\n";

    // ---------- 7. 注意点 ----------
    // ① optional<T&> 不合法（不能用 optional 表达"引用可能不存在"），要用 T*
    // ② 无值时解引用 *opt 是未定义行为，必须先用 has_value()/if 判断
    // ③ optional 有值判断和"值为 0/空字符串"无关，它区分的是"有没有"

    cout << "\n结论：optional 让\"没有值\"成为类型系统的一部分，而不是靠 -1 或空指针约定\n";

    return 0;
}
