// 04_nullptr : nullptr 与类型安全
#include <cstddef>
#include <iostream>
#include <memory>
#include <type_traits>
using namespace std;

// 两个重载：一个吃整数，一个吃指针
void f(int)   { cout << "  选中 f(int)\n"; }
void f(char*) { cout << "  选中 f(char*)\n"; }

// 模板能暴露 NULL 的真实类型
template <typename T>
void g(T) { cout << "  T 是 int? " << is_same_v<T, int> << '\n'; }

int main()
{
    // ---------- 1. NULL 不是指针类型 ----------
    cout << "1 NULL 的真面目\n";
    cout << "  decltype(NULL) 是整数类型: " << is_integral_v<decltype(NULL)> << '\n';
    cout << "  sizeof(NULL)=" << sizeof(NULL)
         << "  sizeof(void*)=" << sizeof(void*) << '\n';

    // ---------- 2. 重载决议 ----------
    // f(NULL);   // GCC 下直接二义性报错：NULL 是 __null，既能转 int 又能转 char*
    //            // 有些编译器会静默选中 f(int) —— 两种都是坑
    cout << "2 重载决议\n";
    cout << "f(0):\n";
    f(0);
    cout << "f(nullptr):\n";
    f(nullptr);
    cout << "f(static_cast<char*>(0)):\n";
    f(static_cast<char*>(0));


    // ---------- 3. 模板推导 ----------
    cout << "3 模板推导\n";
    cout << "g(0):\n";
    g(0);
    cout << "g(NULL):\n";
    g(NULL);
    cout << "g(nullptr):\n";
    g(nullptr);


    // ---------- 4. 转换能力 ----------
    cout << "4 转换能力\n";
    int* pi = nullptr;
    void (*fp)() = nullptr;
    bool b(nullptr);           // 注意：bool b = nullptr; 是错的
    cout << "  int* 为空: " << (pi == nullptr) << '\n';
    cout << "  函数指针为空: " << (fp == nullptr) << '\n';
    cout << "  转 bool = " << b << '\n';
    // int n = nullptr;        // 编译错误：不能转整数

    // ---------- 5. 智能指针与默认参数 ----------
    cout << "5 智能指针与默认参数\n";
    unique_ptr<int> up = nullptr;
    shared_ptr<int> sp;
    cout << "  unique_ptr 为空: " << (up == nullptr) << '\n';
    cout << "  shared_ptr 为空: " << (sp == nullptr) << '\n';

    auto open_file = [](const char* name, int* opt = nullptr) {
        cout << "  打开 " << name << "，opt 为空: " << (opt == nullptr) << '\n';
    };
    open_file("a.txt");

    cout << "\n结论：NULL 是整数宏，nullptr 才是真正的空指针；要指针就用 nullptr\n";
    

    return 0;
}
