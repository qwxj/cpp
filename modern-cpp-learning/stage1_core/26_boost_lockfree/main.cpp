// 26_boost_lockfree : Boost.Lockfree 用法（header-only，不需要链接库）
#include <boost/lockfree/queue.hpp>
#include <boost/lockfree/spsc_queue.hpp>
#include <boost/lockfree/stack.hpp>
#include <iostream>
#include <thread>
using namespace std;

int main()
{
    // ---------- 1. spsc_queue：单生产者单消费者，最快，FIFO ----------
    // capacity<N> 让内存在编译期定长分配（真无锁）；不写则运行时分配
    boost::lockfree::spsc_queue<int, boost::lockfree::capacity<1024>> spsc;

    thread prod([&] {
        for (int i = 1; i <= 5; ++i)
            while (!spsc.push(i)) { }        // 满 → 返回 false，自己决定怎么等
    });
    thread cons([&] {
        int v = 0;
        for (int i = 0; i < 5; ++i)
        {
            while (!spsc.pop(v)) { }         // 空 → 返回 false
            cout << v << ' ';
        }
        cout << endl;
    });
    prod.join();
    cons.join();
    cout << "spsc: empty=" << spsc.empty()
         << " read_available=" << spsc.read_available() << endl;

    // ---------- 2. queue：多生产者 / 多消费者，FIFO ----------
    boost::lockfree::queue<int, boost::lockfree::capacity<1024>> q;

    thread p1([&] { for (int i = 1; i <= 5; ++i) while (!q.push(i)) { } });
    thread p2([&] { for (int i = 11; i <= 15; ++i) while (!q.push(i)) { } });
    p1.join();
    p2.join();                               // 先生产完再消费，顺序才稳定

    int v = 0;
    int sum = 0;
    int n = 0;
    while (q.pop(v)) { sum += v; ++n; }
    cout << "queue: n=" << n << " sum=" << sum << " empty=" << q.empty() << endl;

    // ---------- 3. consume_all：一次清空，传一个处理函数 ----------
    boost::lockfree::queue<int, boost::lockfree::capacity<64>> q2;
    for (int i = 1; i <= 4; ++i) q2.push(i);

    int total = 0;
    q2.consume_all([&total](int x) { total += x; });
    cout << "consume_all: total=" << total << " empty=" << q2.empty() << endl;

    // ---------- 4. stack：无锁栈，LIFO ----------
    boost::lockfree::stack<int, boost::lockfree::capacity<16>> st;
    st.push(1);
    st.push(2);
    st.push(3);
    cout << "stack 弹出顺序:";
    int top = 0;
    while (st.pop(top)) cout << ' ' << top;
    cout << endl;

    return 0;
}
