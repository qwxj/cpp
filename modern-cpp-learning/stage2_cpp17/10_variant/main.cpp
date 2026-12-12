// 10_variant : std::variant
#include <iostream>
#include <string>
#include <variant>
#include <vector>
using namespace std;


// 用 variant 表达"要么是值、要么是错误信息"
variant<int, string> parse_int(const string& s)
{
    try
    {
        return stoi(s);                        // 成功：存 int
    }
    catch (const exception&)
    {
        return string("解析失败: " + s);        // 失败：存错误信息
    }
}



int main()
{
    // ---------- 1. 基本用法：同一变量可以装不同类型 ----------
    cout << "1 基本用法\n";
    variant<int, string, double> v;
    cout << "  默认构造后 index=" << v.index() << "（指向第 0 个类型 int）\n";

    v = 42;
    cout << "  赋值 42：index=" << v.index()
         << "  是 int? " << holds_alternative<int>(v) << '\n';

    v = string("hello");
    cout << "  赋值 string：index=" << v.index()
         << "  是 string? " << holds_alternative<string>(v) << '\n';

    v = 3.14;
    cout << "  赋值 3.14：index=" << v.index() << '\n';


    // ---------- 2. 取值：get<T> 或 get<下标> ----------
    cout << "2 取值\n";
    v = 7;
    cout << "  get<int>(v) = " << get<int>(v) << '\n';
    cout << "  get<0>(v)   = " << get<0>(v) << '\n';

    try
    {
        cout << get<string>(v) << '\n';     // 当前存的是 int，类型不符
    }
    catch (const bad_variant_access& e)
    {
        cout << "  类型不符时抛异常: " << e.what() << '\n';
    }


    // ---------- 3. visit：对当前持有的类型统一处理 ----------
    cout << "3 visit 访问\n";
    variant<int, string, double> a = 1, b = string("str"), c = 2.5;

    auto show = [](const auto& x) { cout << "  " << x << '\n'; };
    visit(show, a);
    visit(show, b);
    visit(show, c);


    // ---------- 4. 用 visit + 分支处理不同类型 ----------
    cout << "4 visit 里判类型\n";
    auto describe = [](const auto& x)
    {
        using T = decay_t<decltype(x)>;
        if constexpr (is_same_v<T, int>)          cout << "  整数: " << x << '\n';
        else if constexpr (is_same_v<T, string>)  cout << "  字符串: " << x << '\n';
        else                                       cout << "  浮点: " << x << '\n';
    };
    visit(describe, a);
    visit(describe, b);
    visit(describe, c);


    // ---------- 5. 实际用途：返回值 + 错误信息 ----------
    cout << "5 结果或错误\n";
    vector<string> inputs{"123", "abc", "7x"};
    for (const auto& s : inputs)
    {
        auto r = parse_int(s);
        if (holds_alternative<int>(r))
            cout << "  " << s << " -> 数字 " << get<int>(r) << '\n';
        else
            cout << "  " << s << " -> " << get<string>(r) << '\n';
    }


     // ---------- 6. 内存与默认构造 ----------
    cout << "6 内存与 monostate\n";
    cout << "  sizeof(int)=" << sizeof(int)
         << "  sizeof(variant<int,string,double>)=" << sizeof(variant<int, string, double>) << '\n';
    cout << "  （大小 = 最大成员 + 索引，按最大成员对齐）\n";

    // 第一个类型不可默认构造时，用 monostate 占位
    struct NoDefault { NoDefault(int) {} };
    variant<monostate, NoDefault> nv;       // 可以默认构造，当前持有 monostate
    cout << "  variant<monostate, NoDefault> 默认 index=" << nv.index() << '\n';

    // ---------- 7. 注意点 ----------
    // ① 类型必须唯一（variant<int,int> 不合法）
    // ② 任何类型都可能抛异常构造失败 → valueless_by_exception() 为 true
    // ③ 访问前要么 holds_alternative，要么 try，要么用 visit 一次处理完

    cout << "\n结论：variant 是\"类型安全的 union + 标签\"，visit 是它的正确打开方式\n";
    return 0;

}
