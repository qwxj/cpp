// 19_move_forward : std::move 与完美转发
#include <iostream>
#include <string>
#include <utility>
using namespace std;

struct Tracker
{
    string name;
    explicit Tracker(string n): name(std::move(n)) {  cout << "  [构造] " << name << '\n';}
    Tracker(const Tracker& t): name(t.name){cout << "  [拷贝构造] " << name << '\n';}
    Tracker(Tracker&& t) noexcept: name(std::move(t.name)) { cout << "  [移动构造]\n";}


    Tracker& operator=(const Tracker& t){  name = t.name; cout << "  [拷贝赋值]\n"; return *this;}
    Tracker& operator=(Tracker&& t) noexcept{ name=std::move(t.name); cout << "  [移动赋值]\n";  return *this;}

};

void consume(Tracker t) { cout << "  consume 被调用\n"; }

// 完美转发：T&& 是转发引用，forward<T> 把实参的左右值属性原样传下去
template <typename T>
void forward_to(T&& x)
{
    cout << "  forward_to\n";
    consume(std::forward<T>(x));
}

int main()
{
    // ---------- 1. 拷贝 vs 移动 ----------
    cout << "1 拷贝与移动\n";
    Tracker a("alpha");
    cout << "  拷贝构造:\n";
    Tracker b = a;
    cout << "  移动构造:\n";
    Tracker c = std::move(a);
    

    // ---------- 2. std::move 本身什么都不做 ----------
    cout << "2 std::move 只是转型\n";
    Tracker d("delta");
    std::move(d);                          // 单独一行：不会发生任何移动
    cout << "  单独的 std::move 后 d.name=" << d.name << '\n';
    Tracker e = std::move(d);              // 这里才真正调用移动构造


    // ---------- 3. const 对象转出来的仍是 const&&，只能拷贝 ----------
    cout << "3 const 对象无法被移动\n";
    const Tracker f("fixed");
    cout << "  对 const 对象 std::move:\n";
    Tracker g = std::move(f);


    // ---------- 4. 完美转发：左值保持左值、右值保持右值 ----------
    cout << "4 完美转发\n";
    cout << "  传左值（应拷贝）:\n";
    Tracker h("h");
    forward_to(h);                         // T=Tracker&，forward 回左值 → 拷贝
    cout << "  传右值（应移动）:\n";
    forward_to(Tracker("temp"));           // T=Tracker，forward 回右值 → 移动

    cout << "\n结论：move 是\"我要把它当右值用\"的声明；forward 是\"原样传下去\"；返回值别写 move\n";


    return 0;
}
