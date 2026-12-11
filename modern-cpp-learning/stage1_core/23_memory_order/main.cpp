// 23_memory_order : 内存序
#include <atomic>
#include <iostream>
#include <thread>
#include <vector>
using namespace std;

int payload = 0;                  // 普通变量，非原子
atomic<bool> ready{false};        // 标志位，原子


void producer()
{
    payload = 42;                               // 1. 先写数据
    ready.store(true, memory_order_release);    // 2. 再发布（前面的写不会排到它之后）
}

void consumer()
{
    while (!ready.load(memory_order_acquire))   // 3. 等发布（后面的读不会排到它之前）
    {
    }
    cout << "consumer 看到 payload=" << payload << endl;   // 4. 这里一定能看到 42
}


int main()
{
    // ---------- 1. relaxed：只保证原子性，不保证任何顺序 ----------
    atomic<int> cnt{0};
    {
        vector<thread> ts;
        for (int i = 0; i < 4; ++i)
            ts.emplace_back([&] {
                for (int k = 0; k < 100000; ++k)
                    cnt.fetch_add(1, memory_order_relaxed);
            });
        for (auto& t : ts) t.join();
    }
    cout << "relaxed 计数=" << cnt.load(memory_order_relaxed) << endl;
    
    
    // ---------- 2. release / acquire：把非原子数据安全地交给另一个线程 ----------
    {
        thread c(consumer);
        thread p(producer);
        
        p.join();
        c.join();
    }


    // ---------- 3. 不写内存序 = seq_cst，最严格也最安全 ----------
    atomic<int> seq{0};
    {
        thread t1([&] { ++seq; });      // 等价 seq.fetch_add(1, memory_order_seq_cst)
        thread t2([&] { ++seq; });
        t1.join();
        t2.join();
    }
    cout << "默认 seq_cst 计数=" << seq.load() << endl;

    // 一句话：拿不准就用默认（seq_cst）；纯计数用 relaxed；发布-订阅用 release/acquire。


    return 0;
}
