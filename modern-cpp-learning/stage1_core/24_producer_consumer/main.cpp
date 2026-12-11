// 24_producer_consumer : 线程安全队列（mutex + condition_variable）
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <utility>
using namespace std;


template<typename T>
class ThreadSafeQueue
{
public:
    void push(T v)
    {
        {
            lock_guard<mutex> lk(m_);
            q_.push(move(v));
        }
        cv_.notify_one();
    }

    bool pop(T& out)
    {
        unique_lock<mutex> lk(m_);
        cv_.wait(lk, [this]{return !q_.empty() || closed_;});
        if(q_.empty()) return false;
        out = move(q_.front());
        q_.pop();
        return true;
    }

    void close()
    {
        {
            lock_guard<mutex> lk(m_);
            closed_ = true;
        }
        cv_.notify_one();
    }
    

    size_t size() const
    {
        lock_guard<mutex> lk(m_);
        return q_.size();
    }


private:
    mutable mutex m_;
    condition_variable cv_;
    queue<T> q_;
    bool closed_ = false;
};

int main()
{
    ThreadSafeQueue<int> q;

    thread prod([&] {
        for (int i = 1; i <= 10; ++i) q.push(i);
        q.close();                               // 生产完关闭队列
        cout << "[prod] 生产 10 个，已关闭队列" << endl;
    });

    // 两个消费者各算各的，互不共享变量 → 没有数据竞争
    int sum1 = 0, cnt1 = 0, sum2 = 0, cnt2 = 0;
    thread c1([&] {
        int v = 0;
        while (q.pop(v)) { sum1 += v; ++cnt1; }
    });
    thread c2([&] {
        int v = 0;
        while (q.pop(v)) { sum2 += v; ++cnt2; }
    });

    prod.join();
    c1.join();
    c2.join();

    cout << "total count=" << cnt1 + cnt2 << " total sum=" << sum1 + sum2 << endl;

    return 0;
}
