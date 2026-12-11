// 16_associative : 关联容器 map/unordered_map
#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;


int main()
{
    map<string ,int> age;
    age["tom"] = 30;
    age.insert({"amy", 24});
    age.emplace("bob", 35);  // 原地构造

    cout << "tom=" << age["tom"] << endl;
    cout << "size=" << age.size() << endl;

    // 坑：用 [] 查询会插入！value 被默认构造为 0
    cout << "unknown=" << age["unknown"] << " size=" << age.size() << endl;

    // 正确查询：find
    auto it = age.find("nobody");
    if (it == age.end()) cout << "nobody not found" << endl;

    it = age.find("amy");
    if (it != age.end()) cout << "amy=" << it->second << endl;

    // 遍历按 key 升序
    for (const auto& kv : age) cout << kv.first << ":" << kv.second << ' ';
    cout << endl;

    age.erase("unknown");
    cout << "after erase size=" << age.size() << endl;


    // ---------- unordered_map：哈希表，平均 O(1)，遍历顺序不保证 ----------
    unordered_map<string, int> stock;
    stock["apple"] = 10;
    stock["banana"] = 5;
    stock["cherry"] = 7;
    stock["apple"] += 3;             // 可以直接累加

    cout << "apple=" << stock["apple"] << endl;
    cout << "has banana=" << (stock.find("banana") != stock.end()) << endl;
    cout << "has durian=" << stock.count("durian") << endl;

    // 无序：先把 key 收集起来排序，输出才稳定
    vector<string> keys;
    for (const auto& kv : stock) keys.push_back(kv.first);
    sort(keys.begin(), keys.end());
    for (const auto& k : keys) cout << k << ":" << stock[k] << ' ';
    cout << endl;


    // ---------- set：只存 key，自动去重并排序 ----------
    set<int> s{3, 1, 2, 3, 1};
    s.insert(5);
    cout << "set size=" << s.size() << " has 2=" << (s.count(2) > 0) << endl;
    for (int x : s) cout << x << ' ';
    cout << endl;

    return 0;
}
