// 21_condition_variable : 条件变量
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>
using namespace std;

int main()
{
    // ---------- 1. 最基本的等待 / 通知 ----------
    {
        mutex m;
        condition_variable cv;
        bool ready = false;

        thread t([&] {
            unique_lock<mutex> lk(m);
            // 带谓词的 wait：醒来先检查条件，不满足继续睡（自动处理虚假唤醒）
            cv.wait(lk, [&] { return ready; });
            cout << "[1] worker: 被唤醒，ready=" << ready << endl;
        });

        this_thread::sleep_for(chrono::milliseconds(50));   // 确保 worker 已经在等

        cout << "[1] main: 先改状态，再通知" << endl;
        {
            lock_guard<mutex> lk(m);
            ready = true;          // 改共享状态必须在锁内
        }
        cv.notify_one();           // 通知可以放在锁内，也可以放锁外
        t.join();
    }


     // ---------- 2. 生产者消费者：queue + condition_variable ----------
    {
        queue<int> q;
        mutex qm;
        condition_variable qcv;
        bool done = false;

        thread prod([&] {
            for (int i = 1; i <= 5; ++i)
            {
                {
                    lock_guard<mutex> lk(qm);
                    q.push(i);
                }
                qcv.notify_one();
            }
            {
                lock_guard<mutex> lk(qm);
                done = true;
                cout << "[2] producer done" << endl;   // 在锁内打印，输出顺序才稳定
            }
            qcv.notify_all();
        });

        thread cons([&] {
            vector<int> got;
            unique_lock<mutex> lk(qm);
            while (true)
            {
                qcv.wait(lk, [&] { return !q.empty() || done; });
                while (!q.empty())
                {
                    got.push_back(q.front());
                    q.pop();
                }
                if (done) break;
            }
            lk.unlock();                               // 打印时不占锁
            cout << "[2] consumer got:";
            for (int v : got) cout << ' ' << v;
            cout << endl;
        });

        prod.join();
        cons.join();
    }


    return 0;
}
