// 19_thread : thread
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>
using namespace std;


// 线程入口：普通函数也行
void work(int id, int delay_ms)
{
    this_thread::sleep_for(chrono::milliseconds(delay_ms));
    cout << "[t2] worker " << id << " done" << endl;
}



int main()
{
    // ---------- 1. 创建线程 + join ----------
    thread t1([]{ cout << "[t1] running" << endl; });
    bool joinable_before = t1.joinable();
    t1.join();                                   // 等线程结束，否则 main 退出会 terminate
    cout << "joinable before join=" << joinable_before
         << " after=" << t1.joinable() << endl;


    // ---------- 2. 带参数：默认按值拷贝 ----------
    thread t2(work, 1, 50);
    t2.join();


      // ---------- 3. 想传引用必须用 std::ref，否则改的是副本 ----------
    int value = 0;
    thread t3([](int& v) { v = 42; }, ref(value));
    t3.join();
    cout << "value=" << value << endl;


      // ---------- 4. 多线程分段求和：各写各的元素，没有数据竞争 ----------
    const int n = 4;
    vector<int> part(n, 0);
    vector<thread> pool;

    for (int i = 0; i < n; ++i)
    {
        pool.emplace_back([&part, i] {
            for (int k = 0; k < 1000; ++k) part[i] += k;   // 只碰 part[i]
        });
    }
    for (auto& t : pool) t.join();

    int sum = 0;
    for (int x : part) sum += x;
    cout << "sum=" << sum << endl;


    
    // ---------- 5. 线程 id / 硬件并发数 ----------
    thread::id child_id{};
    thread t5([&child_id] { child_id = this_thread::get_id(); });
    t5.join();
    cout << "child id != main id=" << (child_id != this_thread::get_id()) << endl;
    cout << "hw concurrency > 0=" << (thread::hardware_concurrency() > 0) << endl;

    return 0;
}
