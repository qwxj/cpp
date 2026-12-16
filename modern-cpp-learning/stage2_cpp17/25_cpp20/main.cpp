// 25_cpp20_overview : Concepts / Ranges / Coroutines 最小示例
#include <algorithm>
#include <concepts>
#include <coroutine>
#include <iostream>
#include <ranges>
#include <vector>
using namespace std;


// ---------- 1. Concepts：把"约束"写成可读的英文句子 ----------
template<typename T>
concept Addable = requires(T a, T b){a+b;};

template <Addable T>
T add(T a, T b){return a+b;}

template<std::integral T>
T twice(T x){return x*2;}


// ---------- 2. Ranges：用管道拼操作，不产生中间容器 ----------
void ranges_demo()
{
    vector<int> v{1,2,3,4,5,6};

    for(int x:v | views::filter([](int x){return x%2==0;}) 
                | views::transform([](int x){return x*x;}))
            cout<<' '<<x;
    cout<<endl;

    ranges::sort(v, greater<int>{});
    for(int x:v)cout<<' '<<x;
    cout<<endl;
}

// ---------- 3. 协程：一个最小的生成器 ----------
// 目前看不懂
template <typename T>
struct Gen
{
    struct promise_type
    {
        T value;
        Gen get_return_object() { return Gen{coroutine_handle<promise_type>::from_promise(*this)}; }
        suspend_always initial_suspend() noexcept { return {}; }
        suspend_always final_suspend() noexcept { return {}; }
        suspend_always yield_value(T v) { value = v; return {}; }
        void return_void() {}
        void unhandled_exception() { terminate(); }
    };

    coroutine_handle<promise_type> h;
    explicit Gen(coroutine_handle<promise_type> hh) : h(hh) {}
    ~Gen() { if (h) h.destroy(); }
    Gen(const Gen&) = delete;
    Gen& operator=(const Gen&) = delete;

    bool resume()
    {
        if (!h || h.done()) return false;
        h.resume();
        return !h.done();
    }
    T value() const { return h.promise().value; }
};

Gen<int> squares(int n)
{
    for (int i = 1; i <= n; ++i)
        co_yield i * i;          // 每 yield 一次就挂起，等下一次 resume
}


int main()
{
    cout << "1 concepts\n";
    cout << "  add(2,3)=" << add(2, 3)
         << "  add(1.5,2.5)=" << add(1.5, 2.5) << '\n';
    cout << "  twice(21)=" << twice(21) << '\n';

    cout << "2 ranges\n";
    ranges_demo();

    cout << "3 coroutine\n";
    auto g = squares(4);
    while (g.resume())
        cout << ' ' << g.value();
    cout << '\n';

    cout << "\n结论：concept 约束模板、ranges 组合算法、协程写生成器\n";
    return 0;
}

