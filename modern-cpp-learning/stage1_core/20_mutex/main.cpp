// 20_mutex : mutex/lock_guard/unique_lock
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>
using namespace std;

int counter = 0;
mutex mtx;                                  // 保护 counter

void add_without_lock()
{
    for (int i = 0; i < 200000; ++i) ++counter;   // 数据竞争，结果不确定
}

void add_with_lock()
{
    for (int i = 0; i < 200000; ++i)
    {
        lock_guard<mutex> lock(mtx);              // 构造加锁，析构解锁（RAII）
        ++counter;
    }
}

int main()
{
    // ---------- 1. 不加锁：丢更新 ----------
    counter = 0;
    {
        vector<thread> ts;
        for (int i = 0; i < 4; ++i) ts.emplace_back(add_without_lock);
        for (auto& t : ts) t.join();
    }
    cout << "without lock=" << counter << " less than 800000=" << (counter < 800000) << endl;

    // ---------- 2. 加锁：结果确定 ----------
    counter = 0;
    {
        vector<thread> ts;
        for (int i = 0; i < 4; ++i) ts.emplace_back(add_with_lock);
        for (auto& t : ts) t.join();
    }
    cout << "with lock=" << counter << endl;

    // ---------- 3. lock_guard vs unique_lock ----------
    // lock_guard  : 最轻，构造加锁、析构解锁，不能手动解锁
    // unique_lock : 可延迟加锁、提前解锁、转移所有权、配合条件变量
    {
        unique_lock<mutex> ul(mtx, defer_lock);   // 先不加锁
        cout << "owns_lock before=" << ul.owns_lock() << endl;
        ul.lock();
        cout << "owns_lock after=" << ul.owns_lock() << endl;
        ul.unlock();                              // 提前解锁
        cout << "owns_lock after unlock=" << ul.owns_lock() << endl;
    }

    // ---------- 4. 同时锁两个 mutex：用 std::lock 避免死锁 ----------
    mutex m1, m2;
    {
        lock(m1, m2);                             // 一次性锁住，内部按序，不会死锁
        lock_guard<mutex> g1(m1, adopt_lock);     // 已经锁了，只接管不解锁
        lock_guard<mutex> g2(m2, adopt_lock);
        cout << "locked both" << endl;
    }
    // C++17 起更简单：scoped_lock lk(m1, m2);

    return 0;
}
