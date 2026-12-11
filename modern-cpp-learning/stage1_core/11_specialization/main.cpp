// 11_specialization : 模板特化与偏特化
#include <iostream>
#include <string>
#include <utility>
using namespace std;

template <typename T>
struct Traits
{
    static const char* name() { return "unknown"; }
};

template <>
struct Traits<int>
{
    static const char* name() { return "int"; }
};

template <typename T>
struct Traits<T*>
{
    static const char* name() { return "pointer"; }
};

template <typename T, typename U>
struct Traits<pair<T, U>>
{
    static const char* name() { return "pair"; }
};

template <typename T>
void show(T) { cout << "generic" << endl; }

template <>
void show<int>(int) { cout << "int spec" << endl; }

int main()
{
    cout << Traits<double>::name() << endl;
    cout << Traits<int>::name() << endl;
    cout << Traits<int*>::name() << endl;
    cout << Traits<pair<int, double>>::name() << endl;

    show(1);
    show(1.0);
    show("hi");
    return 0;
}
