// 22_atomic : atomic
#include <atomic>
#include <iostream>
#include <thread>
#include <vector>
using namespace std;

atomic<int> counter{0};            // 原子变量，不会丢更新


void add()
{
    for (int i = 0; i < 200000; ++i) ++counter;   // 原子自增
}

int main()
{
    // ---------- 1. 多线程自增：结果确定 ----------
    {
        vector<thread> ts;
        for (int i = 0; i < 4; ++i) ts.emplace_back(add);
        for (auto& t : ts) t.join();
    }
    cout << "counter=" << counter.load() << endl;

    // ---------- 2. 基本操作 ----------
    atomic<int> a{10};
    cout << "load=" << a.load() << endl;
    a.store(20);
    cout << "store 20 后=" << a.load() << endl;
    cout << "fetch_add(5) 返回旧值=" << a.fetch_add(5) << " 现在=" << a.load() << endl;
    cout << "fetch_sub(3) 返回旧值=" << a.fetch_sub(3) << " 现在=" << a.load() << endl;

    ++a;                              // 前置自增
    cout << "++a 后=" << a.load() << endl;
    a++;                              // 后置自增
    cout << "a++ 后=" << a.load() << endl;


    // ---------- 3. compare_exchange_weak：CAS，无锁编程的基础 ----------
    atomic<int> cas{100};

    int expected = 100;
    bool ok = cas.compare_exchange_weak(expected, 200);   // 相等才换成 200
    cout << "第一次 CAS ok=" << ok << " 现在=" << cas.load() << endl;

    expected = 999;                                       // 故意给错
    ok = cas.compare_exchange_weak(expected, 300);
    cout << "第二次 CAS ok=" << ok << " expected 被改成=" << expected << endl;

    // ---------- 4. 是否无锁 ----------
    cout << "int 无锁=" << counter.is_lock_free() << endl;
    
    return 0;
}
