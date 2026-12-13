// 11_any : std::any
#include <any>
#include <iostream>
#include <map>
#include <string>
#include <typeinfo>
using namespace std;

int main()
{
     // ---------- 1. 存任意类型 ----------
    cout << "1 基本用法\n";
    any a;

    cout << "  默认构造 has_value=" << a.has_value() << '\n';

    a = 42;
    cout << "  存 int 后 has_value=" << a.has_value()
         << "  type==int? " << (a.type() == typeid(int)) << '\n';

    a = string("hello");
    cout << "  存 string 后 type==string? " << (a.type() == typeid(string)) << '\n';

    a = 3.14;
    cout << "  存 double 后 type==double? " << (a.type() == typeid(double)) << '\n';

    // ---------- 2. any_cast 取值 ----------
    cout << "2 取值\n";
    a = 7;
    cout << "  any_cast<int>(a) = " << any_cast<int>(a) << '\n';

    try
    {
        cout << any_cast<string>(a) << '\n';   // 类型不符
    }
    catch (const bad_any_cast& e)
    {
        cout << "  类型不符抛异常: " << e.what() << '\n';
    }

    // 指针版：失败返回 nullptr，不抛异常
    if (auto* p = any_cast<int>(&a)) cout << "  指针版成功: " << *p << '\n';
    if (auto* p = any_cast<string>(&a)) cout << "  指针版失败: " << *p << '\n';
    else                                 cout << "  指针版失败返回 nullptr\n";

    // 引用版：可以直接改里面的值
    any_cast<int&>(a) = 100;
    cout << "  引用版修改后: " << any_cast<int>(a) << '\n';


    // ---------- 3. 内存：固定大小 + 大对象堆分配 ----------
    cout << "3 内存开销\n";
    cout << "  sizeof(any)=" << sizeof(any)
         << "  sizeof(int)=" << sizeof(int) << '\n';
    cout << "  小对象（如 int）内联存储；大对象会 new 一份\n";

    struct Big { char data[128]; };
    any big = Big{};
    cout << "  sizeof(Big)=" << sizeof(Big) << "  存进 any 后 any 仍只占 "
         << sizeof(any) << " 字节（内容在堆上）\n";

    // ---------- 4. 典型用途：配置表 / 属性系统 ----------
    cout << "4 配置表\n";
    map<string, any> config;
    config["port"]   = 8080;
    config["name"]   = string("sensor_server");
    config["debug"]  = true;
    config["rate"]   = 10.5;

    cout << "  name  = " << any_cast<string>(config.at("name")) << '\n';
    cout << "  port  = " << any_cast<int>(config.at("port")) << '\n';
    cout << "  debug = " << any_cast<bool>(config.at("debug")) << '\n';
    cout << "  rate  = " << any_cast<double>(config.at("rate")) << '\n';

    // 不存在/类型不对时用指针版安全读取
    auto it = config.find("timeout");
    if (it == config.end()) cout << "  timeout 未配置\n";

    // ---------- 5. 陷阱 ----------
    // ① any_cast<T> 要求类型精确匹配：存的是 int，用 any_cast<long> 会失败
    // ② 没有编译期类型检查，错误只能在运行期发现
    // ③ 每次取都要写类型，代码可读性差；能用 variant/模板就别用 any

    cout << "\n结论：any = 运行期的\"什么都能装\"，代价是类型安全和性能\n";

    
    return 0;
}
