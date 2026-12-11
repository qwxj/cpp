// 15_containers : 序列容器 vector/deque/list
#include <algorithm>
#include <deque>
#include <iostream>
#include <list>
#include <string>
#include <utility>
#include <vector>
using namespace std;


struct Item
{
    // 有构造函数 emplace_back 才能原地构造；
    // 注意 C++17 的聚合体不能用小括号初始化，C++20 才放开
    Item(int i, string n) : id(i), name(move(n)) {}

    int id;
    string name;
};



int main()
{
    // ---------- vector：连续内存、随机访问、尾部增删快 ----------
    vector<int> v{3, 1, 4};
    v.push_back(5);
    v.insert(v.begin() + 1, 9);        // 中间插入要移动后面所有元素，O(n)
    v.pop_back();
    v[0] = 30;                         // 不检查越界
    v.at(1) = 90;                      // 检查越界，越界抛 out_of_range

    cout << "size=" << v.size() << " empty=" << v.empty() << endl;
    for (size_t i = 0; i < v.size(); ++i) cout << v[i] << ' ';
    cout << endl;
    for (int x : v) cout << x << ' ';  // 范围 for
    cout << endl;

    v.reserve(100);                    // 预留容量，避免反复扩容拷贝
    cout << "reserve ok=" << (v.capacity() >= 100) << endl;


    // ---------- deque：双端队列，头尾插入删除都是 O(1) ----------
    deque<int> dq{2, 3};
    dq.push_front(1);
    dq.push_back(4);
    dq.pop_front();
    cout << "deque: ";
    for (int x : dq) cout << x << ' ';
    cout << endl;


    // ---------- list：双向链表，任意位置插入删除 O(1) ----------
    list<int> ls{1, 2, 3};
    auto it = ls.begin();
    ++it;                              // 指向 2
    ls.insert(it, 99);                 // 在 2 前面插入，其他元素不动
    ls.push_back(4);
    ls.remove(2);                      // 按值删除所有 2
    cout << "list: ";
    for (int x : ls) cout << x << ' ';
    cout << endl;
    ls.sort();                         // 链表不能用 std::sort，要用成员 sort
    ls.reverse();


    // ---------- 放自定义类型 ----------
    vector<Item> items;
    items.push_back(Item(1, "apple"));     // 先构造再移动进去
    items.emplace_back(2, "banana");       // 原地构造，省一次移动
    for (const auto& x : items) cout << x.id << ":" << x.name << ' ';
    cout << endl;

    // ---------- 常用算法 ----------
    vector<int> a{5, 2, 8};
    sort(a.begin(), a.end());
    cout << "max=" << *max_element(a.begin(), a.end()) << endl;
    cout << "count>3=" << count_if(a.begin(), a.end(), [](int x) { return x > 3; }) << endl;

    return 0;

}
