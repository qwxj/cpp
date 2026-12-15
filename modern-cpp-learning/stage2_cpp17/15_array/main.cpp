// 15_array : std::array
#include <algorithm>
#include <array>
#include <iostream>
using namespace std;

// 元素个数是类型的一部分：传参不会退化成指针
template <size_t N>
size_t sum_array(const array<int, N>& a)
{
    size_t s = 0;
    for (int x : a) s += x;
    return s;
}

int main()
{
     // ---------- 1. 定义与初始化 ----------
    cout << "1 定义\n";
    array<int, 4> a{1, 2, 3, 4};
    array<int, 4> b{};                        // 全 0
    cout << "  size=" << a.size() << "  b[0]=" << b[0]
         << "  sizeof=" << sizeof(a) << '\n';

    // ---------- 2. 可以整体赋值（C 数组不行） ----------
    cout << "2 赋值\n";
    b = a;
    cout << "  b == a? " << (b == a) << '\n';
    b[0] = 100;
    cout << "  改 b[0] 后 a[0]=" << a[0] << "  b[0]=" << b[0] << '\n';

    // ---------- 3. 传参不退化 ----------
    cout << "3 传参\n";
    cout << "  sum_array(a)=" << sum_array(a) << '\n';

    // ---------- 4. 常用成员 ----------
    cout << "4 成员\n";
    array<int, 4> c{5, 6, 7, 8};
    c.fill(0);                                // 全部填 0
    cout << "  fill 后 c[0]=" << c[0] << " c[3]=" << c[3] << '\n';

    array<int, 3> d{3, 1, 2};
    cout << "  front=" << d.front() << " back=" << d.back()
         << " at(1)=" << d.at(1) << '\n';
    cout << "  data()[0]=" << d.data()[0] << '\n';   // 传 C 接口用

    sort(d.begin(), d.end());
    cout << "  sort 后: " << d[0] << ' ' << d[1] << ' ' << d[2] << '\n';

    // ---------- 5. 支持 get / 结构化绑定（tuple 协议） ----------
    cout << "5 tuple 协议\n";
    cout << "  get<1>(d)=" << get<1>(d) << '\n';
    auto [x, y, z] = d;
    cout << "  auto [x,y,z]: " << x << ' ' << y << ' ' << z << '\n';

    // ---------- 6. 与 vector 的区别：元素直接内联 ----------
    cout << "6 与 vector 对比\n";
    cout << "  sizeof(array<int,1024>)=" << sizeof(array<int, 1024>)
         << "  sizeof(vector<int>)=" << sizeof(vector<int>) << '\n';
    cout << "  （array 元素就在对象里，vector 只存三个指针，元素在堆上）\n";

    // ---------- 7. 大小可以为 0 ----------
    array<int, 0> empty_arr{};
    cout << "7 零大小\n";
    cout << "  size=" << empty_arr.size() << "  empty=" << empty_arr.empty() << '\n';

    cout << "\n结论：需要定长、无堆分配、能拷贝、能范围 for 的数组，用 array 代替 C 数组\n";

    
    return 0;
}
