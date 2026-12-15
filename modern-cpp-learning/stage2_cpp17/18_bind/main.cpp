// 18_bind : std::bind
#include <functional>
#include <iostream>
#include <string>
using namespace std;
using namespace std::placeholders;   // _1 / _2 ...

int add(int a, int b) { return a + b; }
void show(const string& tag, int v) { cout << "  " << tag << "=" << v << '\n'; }
void incr(int& v) { ++v; }

struct Greeter
{
    string prefix;
    void say(const string& name) { cout << "  " << prefix << " " << name << '\n'; }
};

int main()
{
    // ---------- 1. 固定部分参数 ----------
    cout << "1 固定参数\n";
    auto add10 = bind(add, 10, _1);
    cout << "  add10(5)=" << add10(5) << '\n';

    // ---------- 2. 占位符控制参数顺序（_1 是调用时的第一个实参） ----------
    cout<<"2重排参数"<<endl;
    auto sub2 = bind([](int a,int b){return a-b;}, _2, _1);
    cout<<" sub2(3, 10)="<<sub2(3,10)<<endl;


    // ---------- 3. 绑定成员函数 ----------
    cout << "3 成员函数\n";
    Greeter g{"hi"};
    auto say_hi = bind(&Greeter::say, &g, _1);
    say_hi("bob");


    // ---------- 4. 参数默认是"拷贝"，要引用必须 ref ----------
    cout << "4 引用与拷贝\n";
    int x = 1;
    auto by_val = bind(incr, x);       // 拷贝一份 x 进去
    by_val();
    cout << "  默认拷贝: x=" << x << '\n';

    auto by_ref = bind(incr, ref(x));  // 显式传引用
    by_ref();
    cout << "  ref 传引用: x=" << x << '\n';

    // ---------- 5. 与 lambda 对比 ----------
    cout << "5 bind vs lambda\n";
    auto b = bind(show, "bind", _1);
    b(42);
    auto l = [](int v) { show("lambda", v); };
    l(42);

    // ---------- 6. bind 的结果还能存进 std::function ----------
    cout << "6 存进 function\n";
    function<void(int)> fn = bind(show, "fn", _1);
    fn(7);

    cout << "\n结论：bind 能做的 lambda 都能做，lambda 更直观、可内联；新代码优先 lambda\n";

    return 0;
}
