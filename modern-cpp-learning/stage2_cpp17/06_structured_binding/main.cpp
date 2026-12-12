// 06_structured_binding : 结构化绑定
#include <array>
#include <iostream>
#include <map>
#include <string>
#include <tuple>
#include <utility>
using namespace std;

struct Point
{
    int x;
    int y;
};

pair<int, int> make_pair2() { return {7, 8}; }

int main()
{
    // ---------- 1. 三种支持的类型 ----------
    cout << "1 三种可绑定的对象\n";

    pair<int, string> p{1, "one"};
    auto [pid, pname] = p;                 // ① pair
    cout << "  pair: " << pid << ' ' << pname << '\n';

    tuple<int, double, string> t{2, 3.5, "three"};
    auto [ti, td, ts] = t;                 // ② tuple
    cout << "  tuple: " << ti << ' ' << td << ' ' << ts << '\n';

    array<int, 3> arr{4, 5, 6};
    auto [a0, a1, a2] = arr;               // ③ array / 原生数组也支持
    cout << "  array: " << a0 << ' ' << a1 << ' ' << a2 << '\n';

    Point pt{10, 20};                      // ④ 聚合体（public 成员）
    auto [x, y] = pt;
    cout << "  struct: " << x << ' ' << y << '\n';


    // ---------- 2. 引用语义：决定能不能改原对象 ----------
    cout << "2 引用语义\n";

    Point src{1, 2};

    auto [cx, cy] = src;                   // 拷贝：改的是副本
    cx = 100;
    cout << "  auto     改后 src.x=" << src.x << '\n';

    auto& [rx, ry] = src;                  // 引用：改的是原对象
    rx = 200;
    cout << "  auto&    改后 src.x=" << src.x << '\n';

    const auto& [kx, ky] = src;            // 只读引用
    cout << "  const&   只能读: " << kx << ' ' << ky << '\n';
    // kx = 1;                             // 编译错误

    // ---------- 3. 遍历容器 ----------
    cout << "3 遍历\n";

    map<string, int> stock{{"apple", 10}, {"banana", 5}};
    for (const auto& [name, count] : stock)          // 只读遍历
        cout << "  " << name << "=" << count << '\n';

    for (auto& [name, count] : stock)                // 改 value 可以
        count += 100;                                 // key 是 const，不能改
    for (const auto& [name, count] : stock)
        cout << "  " << name << "=" << count << '\n';

    // ---------- 4. 与 if 初始化语句结合（C++17） ----------
    cout << "4 if 里绑定\n";

    auto [it, inserted] = stock.insert({"cherry", 7});
    cout << "  insert 成功=" << inserted << "  key=" << it->first << '\n';

    if (auto [it2, ok] = stock.insert({"cherry", 99}); !ok)
        cout << "  cherry 已存在，值是 " << it2->second << '\n';

    // ---------- 5. 从函数返回值直接拆 ----------
    cout << "5 函数返回值\n";
    auto [f1, f2] = make_pair2();
    cout << "  " << f1 << ' ' << f2 << '\n';

    // ---------- 6. 常见坑 ----------
    cout << "6 常见坑\n";
    // ① auto [a,b] = obj 会把整个对象拷贝一份，即使你只用其中一个字段
    // ② 结构化绑定不能单独声明：auto [a,b]; 是错的，必须初始化
    // ③ 绑定名不是变量，是"隐藏对象成员的别名"，不能取地址做独立变量用
    cout << "  （见代码注释：会整体拷贝 / 必须初始化 / 不能单独声明）\n";

    cout << "\n结论：引用和 const 要显式写，默认 auto 是拷贝\n";
    
    return 0;
}
