// 14_raii : RAII
#include <cstdio>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
using namespace std;


class File
{
public:
    explicit File(const string& path) : fp_(fopen(path.c_str(), "w"))
    {
        if(!fp_) throw runtime_error("open failed: " + path);
        cout<<"open "<<path<<endl;
    }

    ~File()
    {
        if (fp_) { fclose(fp_); cout << "close file" << endl; }
    }

    // 禁止拷贝
    File(const File&)=delete;  
    File& operator=(const File&)=delete;

    void write(const string& s) { fputs(s.c_str(), fp_); }

private:
    FILE* fp_;
};


// 2. 通用作用域守卫：析构时执行一段代码
class ScopeGuard
{
public:
    explicit ScopeGuard(function<void()> f) : f_(move(f)) {}
    ~ScopeGuard() { if (f_) f_(); }

    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;

    void dismiss() { f_ = nullptr; }   // 手动取消

private:
    function<void()> f_;
};

void may_throw(bool do_throw)
{
    File f("raii_demo.txt");                       // 构造即获取
    ScopeGuard guard([]{ cout << "guard cleanup" << endl; });
    f.write("hello\n");

    if (do_throw) throw runtime_error("boom");     // 抛了也不会漏资源
    cout << "no throw" << endl;
}   // 离开作用域：先析构 guard，再析构 f



int main()
{
     // 1. 正常路径
    may_throw(false);
    cout << "---" << endl;

    // 2. 异常路径：析构依然执行
    try { may_throw(true); }
    catch (const exception& e) { cout << "caught: " << e.what() << endl; }
    cout << "---" << endl;

    // 3. 标准库的 RAII：unique_ptr 管数组
    {
        unique_ptr<int[]> arr(new int[3]{1, 2, 3});
        cout << arr[0] + arr[2] << endl;
    }   // 离开作用域自动 delete[]

    // 4. ScopeGuard 可以手动取消
    {
        ScopeGuard g([]{ cout << "should not print" << endl; });
        g.dismiss();
    }

    cout << "done" << endl;
    return 0;
}
