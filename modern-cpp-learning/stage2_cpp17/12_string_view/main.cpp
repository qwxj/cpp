// 12_string_view : std::string_view
#include <cstring>
#include <iostream>
#include <string>
#include <string_view>
using namespace std;

// 只读字符串参数：用 string_view 可以接收 string、字面量、C 字符串，且不拷贝
size_t count_char(string_view sv, char c)
{
    size_t n = 0;
    for (char ch : sv)
        if (ch == c) ++n;
    return n;
}

int main()
{
    // ---------- 1. 它是什么：指针 + 长度，不拥有内存 ----------
    cout << "1 本质\n";
    string s = "hello world";
    string_view sv = s;                       // 不拷贝，指向 s 的内存
    cout << "  sizeof(string_view)=" << sizeof(string_view)
         << "  sizeof(string)=" << sizeof(string) << '\n';
    cout << "  sv.data() == s.data() ? " << (sv.data() == s.data()) << '\n';

    // ---------- 2. 三种来源都能接 ----------
    cout << "2 来源\n";
    string_view a = "literal";                // 字面量，不拷贝
    string_view b = s;                        // 从 string
    string_view c(s.data() + 6, 5);           // 指针 + 长度
    cout << "  字面量: " << a << '\n';
    cout << "  string: " << b << '\n';
    cout << "  指针+长度: " << c << '\n';

    // ---------- 3. 常用操作：都是"视图"，不产生新内存 ----------
    cout << "3 常用操作\n";
    string_view sub = sv.substr(0, 5);        // 只是移动指针和长度
    cout << "  substr(0,5)=" << sub << "  size=" << sub.size() << '\n';
    cout << "  find(\"world\")=" << sv.find("world") << '\n';

    string_view mut = sv;
    mut.remove_prefix(6);                     // 去头
    cout << "  remove_prefix(6)=" << mut << '\n';
    mut.remove_suffix(3);                     // 去尾
    cout << "  remove_suffix(3)=" << mut << '\n';

    // ---------- 4. 作为函数参数：零拷贝 ----------
    cout << "4 函数参数\n";
    cout << "  count_char(\"hello world\", 'l') = " << count_char("hello world", 'l') << '\n';
    cout << "  count_char(s, 'o') = " << count_char(s, 'o') << '\n';
    cout << "  （传字面量时不会构造临时 string）\n";

    // ---------- 5. 关键陷阱：不保证以 '\\0' 结尾 ----------
    cout << "5 没有 \\0 结尾\n";
    string_view head = sv.substr(0, 5);       // 指向 "hello"，但后面还有 " world"
    cout << "  head=\"" << head << "\"  size=" << head.size()
         << "  strlen(head.data())=" << strlen(head.data()) << '\n';
    cout << "  -> cout 按 size 输出没问题，但 strlen / printf(\"%s\") 会越界读\n";
    cout << "  -> 需要 C 字符串时必须转换: " << string(head).c_str() << '\n';

    // ---------- 6. 最危险的陷阱：悬垂 ----------
    cout << "6 悬垂\n";
    // string_view bad = string("temp");   // 临时 string 立刻销毁 → bad 悬垂，读它就是 UB
    string tmp = string("temp");           // 正确：让被指向的对象活得更久
    string_view ok = tmp;
    cout << "  ok=" << ok << "（tmp 还活着）\n";

    // ---------- 7. 与 string 的转换 ----------
    cout << "7 转换\n";
    string back{sv};                           // string_view → string：显式，会拷贝
    cout << "  string{sv}=" << back << '\n';
    string_view from_str = back;               // string → string_view：隐式
    cout << "  from_str=" << from_str << '\n';
    // string_view 不能隐式转 string，必须显式构造（这是有意的设计）

    cout << "\n结论：string_view 适合\"只读、短生命周期\"的参数，绝不能存起来长期持有\n";

    return 0;
}
