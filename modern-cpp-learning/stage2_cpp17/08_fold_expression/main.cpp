// 08_fold_expression : 折叠表达式
#include <iostream>
#include <string>
using namespace std;

// ---------- 1. 求和：右折叠 vs 左折叠 ----------
template <typename... Ts>
auto sum_right(Ts... args) { return (args + ...); }     // 右折叠：a + (b + c)
template <typename... Ts>
auto sum_left(Ts... args)  { return (... + args); }     // 左折叠：(a + b) + c
template <typename... Ts>
auto sum_init(Ts... args)  { return (0 + ... + args); } // 二元左折叠：带初值 0


// ---------- 2. 运算符不满足结合律时，左右折叠结果不同 ----------
template <typename... Ts>
auto minus_right(Ts... args) { return (args - ...); }   // 10 - (3 - 2)
template <typename... Ts>
auto minus_left(Ts... args)  { return (... - args); }   // (10 - 3) - 2


// ---------- 3. 逗号折叠：最常用的"遍历所有参数" ----------
template <typename... Ts>
void print_all(Ts... args)
{
    ((cout << args << ' '), ...);   // 逗号折叠，顺序从左到右
    cout << '\n';
}

// ---------- 4. 逻辑折叠：全真 / 任一为真 ----------
template <typename... Bs>
bool all_true(Bs... bs) { return (bs && ...); }

template <typename... Bs>
bool any_true(Bs... bs) { return (bs || ...); }


int main()
{
    cout << "1 求和\n";
    cout << "  sum_right(1,2,3,4) = " << sum_right(1, 2, 3, 4) << '\n';
    cout << "  sum_left(1,2,3,4)  = " << sum_left(1, 2, 3, 4) << '\n';
    cout << "  sum_init() 空包    = " << sum_init() << '\n';   // 有初值才敢传空包

    cout << "2 左右折叠的差异（减法）\n";
    cout << "  minus_right(10,3,2) = " << minus_right(10, 3, 2) << '\n';  // 10-(3-2)=9
    cout << "  minus_left(10,3,2)  = " << minus_left(10, 3, 2) << '\n';   // (10-3)-2=5

    cout << "3 逗号折叠打印\n  ";
    print_all(1, 2.5, "three", string("four"));
    print_all();                                    // 空包也合法，只输出换行

    cout << "4 逻辑折叠\n";
    cout << "  all_true(1,1,1) = " << all_true(1, 1, 1) << '\n';
    cout << "  all_true(1,0,1) = " << all_true(1, 0, 1) << '\n';
    cout << "  any_true(0,0,1) = " << any_true(0, 0, 1) << '\n';
    cout << "  all_true() 空包 = " << all_true() << '\n';   // && 空包按 true

    cout << "\n结论：一元折叠要求包非空（&& || , 除外），要支持空包就用二元折叠带初值\n";


    return 0;
}
