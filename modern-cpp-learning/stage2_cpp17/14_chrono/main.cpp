// 14_chrono : std::chrono
#include <chrono>
#include <iostream>
#include <thread>
using namespace std;
using namespace std::chrono;           // duration_cast / steady_clock / system_clock ...
using namespace std::chrono_literals;  // 1s / 100ms / 2h ...

int main()
{
    // ---------- 1. duration：带单位的时长 ----------
    cout << "1 duration\n";
    auto d1 = 1s;
    auto d2 = 1000ms;
    cout << "  1s == 1000ms: " << (d1 == d2) << '\n';
    cout << "  1s 的毫秒数: " << duration_cast<milliseconds>(d1).count() << '\n';
    cout << "  2h+30min 的秒数: " << duration_cast<seconds>(2h + 30min).count() << '\n';

    // ---------- 2. duration_cast：换算会截断 ----------
    cout << "2 duration_cast 截断\n";
    auto ms = 1500ms;
    cout << "  1500ms → 秒: " << duration_cast<seconds>(ms).count() << '\n';
    cout << "  1500ms → 毫秒: " << duration_cast<milliseconds>(ms).count() << '\n';


    // ---------- 3. steady_clock：测耗时，单调递增 ----------
    cout << "3 steady_clock 测耗时\n";
    auto t0 = steady_clock::now();
    this_thread::sleep_for(50ms);
    auto t1 = steady_clock::now();
    auto cost = duration_cast<milliseconds>(t1 - t0);
    cout << "  sleep(50ms) 实测 >= 50ms: " << (cost >= 50ms) << '\n';
    cout << "  实测 < 500ms: " << (cost < 500ms) << '\n';

    // ---------- 4. time_point：时间点做算术 ----------
    cout << "4 time_point\n";
    auto deadline = steady_clock::now() + 100ms;
    cout << "  刚设置 100ms 后到期，已过期? " << (steady_clock::now() > deadline) << '\n';

    // ---------- 5. system_clock：挂钟时间 ----------
    cout << "5 system_clock\n";
    auto now = system_clock::now();
    auto sec = duration_cast<seconds>(now.time_since_epoch()).count();
    cout << "  距离 1970 的秒数 > 0: " << (sec > 0) << '\n';

    // ---------- 6. sleep_until：睡到某个时间点 ----------
    cout << "6 sleep_until\n";
    auto wake = steady_clock::now() + 20ms;
    this_thread::sleep_until(wake);
    cout << "  睡到指定时间点: " << (steady_clock::now() >= wake) << '\n';

    cout << "\n结论：测间隔用 steady_clock，记时间点用 system_clock，duration 带单位防混淆\n";

    
    return 0;
}
