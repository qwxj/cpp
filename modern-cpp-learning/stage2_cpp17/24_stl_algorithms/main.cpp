// 24_stl_algorithms : 算法组合（查询、变换、排序、分区、数值）
#include <algorithm>
#include <iostream>
#include <iterator>
#include <numeric>
#include <vector>
using namespace std;

int main()
{
    vector<int> v{1, 2, 3, 4, 5, 6};

    // ---------- 1. 查询类：不修改容器 ----------
    cout << "1 查询式算法\n";
    cout << "  any_of 存在偶数:  " << any_of(v.begin(), v.end(), [](int x) { return x % 2 == 0; }) << '\n';
    cout << "  all_of 全是正数:  " << all_of(v.begin(), v.end(), [](int x) { return x > 0; }) << '\n';
    cout << "  count_if >3 的个数: " << count_if(v.begin(), v.end(), [](int x) { return x > 3; }) << '\n';

    auto it = find_if(v.begin(), v.end(), [](int x) { return x > 3; });
    cout << "  find_if 第一个 >3:  " << *it << '\n';

    // ---------- 2. 变换 / 过滤 / 数值 ----------
    cout << "2 变换与累加\n";
    vector<int> sq(v.size());
    transform(v.begin(), v.end(), sq.begin(), [](int x) { return x * x; });
    cout << "  transform 平方: ";
    for (int x : sq) cout << x << ' ';
    cout << '\n';

    cout << "  copy_if 偶数: ";
    vector<int> evens;
    copy_if(v.begin(), v.end(), back_inserter(evens), [](int x) { return x % 2 == 0; });
    for (int x : evens) cout << x << ' ';
    cout << '\n';

    cout << "  accumulate 和: " << accumulate(v.begin(), v.end(), 0) << '\n';
    cout << "  reduce 和:     " << reduce(v.begin(), v.end(), 0) << '\n';
    cout << "  transform_reduce 平方和: "
         << transform_reduce(v.begin(), v.end(), v.begin(), 0, plus<int>(), multiplies<int>()) << '\n';

    // ---------- 3. erase-remove 惯用法 ----------
    cout << "3 remove / erase-remove\n";
    vector<int> r{1, 2, 3, 4, 2, 5};
    auto new_end = remove(r.begin(), r.end(), 2);      // 只把不匹配的往前挪
    cout << "  remove 后 size=" << r.size()
         << "  新逻辑末尾下标=" << (new_end - r.begin()) << '\n';
    r.erase(new_end, r.end());                          // 真正缩短
    cout << "  erase 后: ";
    for (int x : r) cout << x << ' ';
    cout << '\n';

    // ---------- 4. 排序 / 二分 / 选择 ----------
    cout << "4 排序相关\n";
    vector<int> s{5, 1, 4, 2, 3};
    sort(s.begin(), s.end());
    cout << "  sort: ";
    for (int x : s) cout << x << ' ';
    cout << '\n';

    cout << "  binary_search(3)=" << binary_search(s.begin(), s.end(), 3) << '\n';
    auto lb = lower_bound(s.begin(), s.end(), 3);
    cout << "  lower_bound(3) 下标=" << (lb - s.begin()) << '\n';

    vector<int> n{5, 3, 1, 4, 2};
    nth_element(n.begin(), n.begin() + 2, n.end());     // 保证下标 2 处是第 3 小
    cout << "  nth_element 后第 3 小=" << n[2] << '\n';

    // ---------- 5. 分区 ----------
    cout << "5 partition\n";
    vector<int> p{1, 2, 3, 4, 5, 6};
    auto mid = partition(p.begin(), p.end(), [](int x) { return x % 2 == 0; });
    cout << "  偶数个数=" << (mid - p.begin()) << '\n';

    vector<int> p2{1, 2, 3, 4, 5, 6};
    stable_partition(p2.begin(), p2.end(), [](int x) { return x % 2 == 0; });
    cout << "  stable_partition 后: ";
    for (int x : p2) cout << x << ' ';
    cout << '\n';

    // ---------- 6. iota / minmax ----------
    cout << "6 iota / fill / minmax\n";
    vector<int> seq(5);
    iota(seq.begin(), seq.end(), 10);                   // 10 11 12 13 14
    cout << "  iota: ";
    for (int x : seq) cout << x << ' ';
    cout << '\n';

    auto [mn, mx] = minmax_element(v.begin(), v.end());
    cout << "  minmax: " << *mn << ' ' << *mx << '\n';

    cout << "\n结论：算法不改变容器大小；remove 要配 erase；排序后才能二分\n";
    return 0;

}
