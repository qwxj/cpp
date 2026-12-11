// 18_iterator : 迭代器与失效
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>
using namespace std;

int main()
{
    // ---------- 1. 四种遍历写法 ----------
    vector<int> v{10, 20, 30, 40};
    for (auto it = v.begin(); it != v.end(); ++it) cout << *it << ' ';
    cout << endl;
    for (auto it = v.rbegin(); it != v.rend(); ++it) cout << *it << ' ';  // 反向迭代器
    cout << endl;
    for (const auto& x : v) cout << x << ' ';
    cout << endl;

    cout << "distance=" << distance(v.begin(), v.end()) << endl;


    // ---------- 2. 失效：vector 扩容后，旧指针和旧迭代器全部作废 ----------
    vector<int> w{1, 2, 3};
    w.reserve(3);
    int* p = w.data();
    cout << "before push cap=" << w.capacity() << endl;
    w.push_back(4);                       // 容量不够 → 重新分配内存
    cout << "after push cap=" << w.capacity() << endl;
    cout << "data 指针变了吗=" << (p != w.data()) << endl;   // p 已悬垂，只能比较不能解引用
    

    // ---------- 3. 遍历中删除：用 erase 的返回值继续 ----------
    vector<int> s{1, 2, 3, 4, 5, 6};
    for (auto it = s.begin(); it != s.end(); )
    {
        if (*it % 2 == 0) it = s.erase(it);   // erase 返回下一个有效位置
        else ++it;
    }
    for (int x : s) cout << x << ' ';
    cout << endl;

    // ---------- 4. map 的两种删除 ----------
    map<string, int> m{{"a", 1}, {"b", 2}, {"c", 3}};
    m.erase("b");                          // 按 key 删
    for (auto it = m.begin(); it != m.end(); )
    {
        if (it->second > 2) it = m.erase(it);   // 按迭代器删，C++11 起返回下一个
        else ++it;
    }
    for (const auto& kv : m) cout << kv.first << ':' << kv.second << ' ';
    cout << endl;


    // ---------- 5. 范围 for 里改容器是未定义行为 ----------
    vector<int> t{1, 2, 3, 4};
    for (size_t i = 0; i < t.size(); ++i)      // 用下标；前提是 size 不变
        if (t[i] % 2 == 0) t[i] *= 10;
    for (int x : t) cout << x << ' ';
    cout << endl;



    return 0;
}
