// 16_tuple : std::tuple
#include <iostream>
#include <string>
#include <tuple>
#include <utility>
using namespace std;

// 一次返回多个值
tuple<int, string, double> get_stats()
{
    return {7, "robot", 3.5};
}

int add(int a, int b) { return a + b; }


int main()
{
    // ---------- 1. 定义与访问 ----------
    cout << "1 定义与访问\n";
    tuple<int, string, double> t{1, "hello", 2.5};
    auto t2 = make_tuple(2, string("world"), 3.5);

    cout << "  get<0>=" << get<0>(t)
         << "  get<1>=" << get<1>(t)
         << "  get<2>=" << get<2>(t) << '\n';

    // 类型唯一时可以用类型取：get<int>
    tuple<int, string> only{5, "x"};
    cout << "  get<int>(only)=" << get<int>(only) << '\n';

    // ---------- 2. 结构化绑定（最常用） ----------
    cout << "2 结构化绑定\n";
    auto [a, b, c] = t;
    cout << "  " << a << ' ' << b << ' ' << c << '\n';

    // ---------- 3. tie：解包到已有变量，ignore 跳过 ----------
    cout << "3 tie 解包\n";
    int x = 0;
    string y;
    double z = 0;
    tie(x, y, z) = t;
    cout << "  tie 后: " << x << ' ' << y << ' ' << z << '\n';

    tie(x, ignore, z) = t2;      // 中间那个不要
    cout << "  ignore 后: " << x << ' ' << z
         << "  y 仍是: " << y << '\n';

    // ---------- 4. 多返回值 ----------
    cout << "4 多返回值\n";
    auto [id, name, weight] = get_stats();
    cout << "  " << id << ' ' << name << ' ' << weight << '\n';

    // ---------- 5. 比较：按元素字典序 ----------
    cout << "5 比较\n";
    tuple<int, int> p{1, 2}, q{1, 3};
    cout << "  {1,2} < {1,3} ? " << (p < q) << '\n';
    cout << "  {1,2} == {1,2} ? " << (p == make_tuple(1, 2)) << '\n';

    // ---------- 6. tuple_cat：拼接 ----------
    cout << "6 tuple_cat\n";
    auto cat = tuple_cat(make_tuple(1, 2), make_tuple(string("abc")));
    cout << "  " << get<0>(cat) << ' ' << get<1>(cat) << ' ' << get<2>(cat) << '\n';

    // ---------- 7. apply：把 tuple 展开成函数实参 ----------
    cout << "7 apply\n";
    auto args = make_tuple(3, 4);
    cout << "  apply(add, {3,4}) = " << apply(add, args) << '\n';

    // ---------- 8. 与 pair 的区别 ----------
    cout << "8 与 pair\n";
    pair<int, int> pr{10, 20};
    cout << "  pair 用 first/second: " << pr.first << ' ' << pr.second << '\n';
    cout << "  pair 就是只有两个元素的 tuple\n";

    // ---------- 9. 内存：无堆分配，按元素类型对齐 ----------
    cout << "9 内存\n";
    cout << "  sizeof(tuple<int,int>)=" << sizeof(tuple<int, int>)
         << "  sizeof(tuple<int,char>)=" << sizeof(tuple<int, char>) << '\n';

    cout << "\n结论：tuple 是\"编译期固定类型的异构组合\"，多返回值优先用结构化绑定\n";

    return 0;
}
