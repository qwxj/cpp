// 23_async_future : thread / async / future / promise
#include <chrono>
#include <future>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
using namespace std;
using namespace std::chrono_literals;

int compute(int x)
{
    this_thread::sleep_for(50ms);
    return x * x;
}

int main()
{
    // ---------- 1. async + future：启动异步任务，get() 取结果 ----------
    cout << "1 async\n";
    auto f1 = async(launch::async, compute, 8);
    cout << "  f1.get()=" << f1.get() << '\n';      // get() 会等待并取值


    // ---------- 2. wait_for：不阻塞地看任务好没好 ----------
    cout << "2 wait_for\n";
    auto f2 = async(launch::async, [] {
        this_thread::sleep_for(100ms);
        return 42;
    });
    cout << "  wait_for(0ms) 超时? " << (f2.wait_for(0ms) == future_status::timeout) << '\n';
    cout << "  wait_for(500ms) 就绪? " << (f2.wait_for(500ms) == future_status::ready) << '\n';
    cout << "  f2.get()=" << f2.get() << '\n';


    // ---------- 3. launch::deferred：不创建线程，get() 时才执行 ----------
    cout << "3 deferred\n";
    auto f3 = async(launch::deferred, [] {
        cout << "  [这时才真正执行]\n";
        return 7;
    });
    cout << "  调用 async 后还没执行\n";
    cout << "  f3.get()=" << f3.get() << '\n';


    // ---------- 4. promise / future：手动“一次性的通道” ----------
    cout << "4 promise / future\n";
    promise<string> pr;
    future<string> fr = pr.get_future();

    thread producer([p = move(pr)]() mutable {
        this_thread::sleep_for(20ms);
        p.set_value("hello from thread");          // 把结果放进去
    });
    cout << "  " << fr.get() << '\n';               // 等 set_value
    producer.join();

    // ---------- 5. 异常会通过 future 传给调用方 ----------
    cout << "5 异常传递\n";
    auto f5 = async(launch::async, []() -> int {
        throw runtime_error("boom");
    });
    try
    {
        f5.get();                                    // 异常在这里重新抛出
    }
    catch (const exception& e)
    {
        cout << "  caught: " << e.what() << '\n';
    }

    // ---------- 6. future 不可拷贝，只能移动；shared_future 可多次读 ----------
    cout << "6 move 与 shared_future\n";
    auto f6 = async(launch::async, [] { return 123; });
    // future<int> bad = f6;                         // 编译错误：不能拷贝
    future<int> f7 = move(f6);
    cout << "  move 后 get()=" << f7.get() << '\n';

    shared_future<int> sf = async(launch::async, [] { return 9; }).share();
    cout << "  shared_future 读两次: " << sf.get() << ' ' << sf.get() << '\n';

    cout << "\n结论：async 发起任务、future 取结果、promise 手动设结果、异常也能传\n";

    
    return 0;
}
