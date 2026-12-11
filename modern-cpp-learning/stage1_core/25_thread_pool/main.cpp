// 25_thread_pool : 固定大小线程池
#include <condition_variable>
#include <functional>
#include <future>
#include <iostream>
#include <memory>
#include <mutex>
#include <queue>
#include <thread>
#include <utility>
#include <vector>
using namespace std;


class ThreadPool
{
public:
    explicit ThreadPool(size_t n)
    {
        for(size_t i=0;i<n;++i)
        {
            workers_.emplace_back([this]{worker_loop(); });
        }
    }

    ~ThreadPool()
    {
        {
            lock_guard<mutex> lk(m_);
            stop_ = true;
        }
        cv_.notify_all();
        for(auto& t: workers_) t.join();
    }


    template <typename T>
    auto submit(T&& t) -> future<decltype(t())>
    {
        using R = decltype(t());
        auto task = make_shared<packaged_task<R()>>(forward<T>(t));
        future<R> fut = task->get_future();
        {
            lock_guard<mutex> lk(m_);
            tasks_.emplace([task]{(*task)(); });
        }

        cv_.notify_one();
        return fut;
    }


private:
    void worker_loop()
    {
        while(true)
        {
            function<void()> job;
            {
                unique_lock<mutex> lk(m_);
                cv_.wait(lk, [this]{return stop_ || !tasks_.empty(); });
                if(stop_ && tasks_.empty()) return;
                job = move(tasks_.front());
                tasks_.pop();
            }
            job();
        }
    }


    vector<thread> workers_;
    queue<function<void()>> tasks_;
    mutex m_;
    condition_variable cv_;
    bool stop_ = false;
};


int main()
{
    ThreadPool pool(4);

    vector<future<int>> results;
    for (int i = 1; i <= 8; ++i)
        results.push_back(pool.submit([i] { return i * i; }));

    int sum = 0;
    cout << "squares:";
    for (auto& f : results)
    {
        int v = f.get();           // 按提交顺序取，所以输出稳定
        sum += v;
        cout << ' ' << v;
    }
    cout << "\nsum=" << sum << endl;



    return 0;
}
