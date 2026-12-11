// 01_overview : C++11 / 14 / 17 特性整体梳理
// 这一节不演示语法，只把三版特性按"语言 / 标准库"分类列出，
// 并标明每项对应本仓库的哪一节，后面 23 节就是按这张表逐个展开。
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Feature
{
    string version;   // C++11 / C++14 / C++17
    string category;  // 语言 / 标准库
    string name;      // 特性
    string where;     // 本仓库对应目录，空表示只作了解
};

int main()
{
    const vector<Feature> table = {
        // ---------------- C++11 语言 ----------------
        {"C++11", "语言", "auto 类型推导", "02_auto"},
        {"C++11", "语言", "decltype", "03_decltype"},
        {"C++11", "语言", "nullptr", "04_nullptr"},
        {"C++11", "语言", "右值引用、移动语义", "stage1_core/04_move_semantics"},
        {"C++11", "语言", "可变参数模板、完美转发", "stage1_core/12_variadic"},
        {"C++11", "语言", "lambda 表达式", "stage1_core/07-lambda"},
        {"C++11", "语言", "=default / =delete", "stage1_core/14_raii"},
        {"C++11", "语言", "override / final", "stage1_core/06_robot_data"},
        {"C++11", "语言", "enum class", ""},
        {"C++11", "语言", "类内成员默认初始化", ""},
        {"C++11", "语言", "static_assert", ""},
        {"C++11", "语言", "范围 for", "stage1_core/15_containers"},
        {"C++11", "语言", "统一初始化 {} 与 initializer_list", "stage1_core/15_containers"},

        // ---------------- C++11 标准库 ----------------
        {"C++11", "标准库", "unique_ptr / shared_ptr / weak_ptr", "stage1_core/05_smart_pointer"},
        {"C++11", "标准库", "thread / mutex / atomic / condition_variable", "stage1_core/19_thread ~ 23_memory_order"},
        {"C++11", "标准库", "future / async / promise", "23_async_future"},
        {"C++11", "标准库", "unordered_map / unordered_set", "stage1_core/16_associative"},
        {"C++11", "标准库", "array / tuple / function / bind", "15_array ~ 18_bind"},
        {"C++11", "标准库", "chrono", "14_chrono"},
        {"C++11", "标准库", "regex", ""},
        {"C++11", "标准库", "random", ""},

        // ---------------- C++14 语言 ----------------
        {"C++14", "语言", "泛型 lambda（参数写 auto）", "stage1_core/07-lambda"},
        {"C++14", "语言", "函数返回类型推导（auto f()）", "02_auto"},
        {"C++14", "语言", "decltype(auto)", "03_decltype"},
        {"C++14", "语言", "变量模板", ""},
        {"C++14", "语言", "二进制字面量 0b1010、数字分隔符 1'000'000", ""},
        {"C++14", "语言", "放宽 constexpr（可含循环和分支）", "05_constexpr"},

        // ---------------- C++14 标准库 ----------------
        {"C++14", "标准库", "make_unique", "stage1_core/05_smart_pointer"},
        {"C++14", "标准库", "透明函数对象 less<> / greater<>", "stage1_core/08_functor"},
        {"C++14", "标准库", "chrono 字面量（100ms）", "14_chrono"},
        {"C++14", "标准库", "integer_sequence", ""},
        {"C++14", "标准库", "shared_timed_mutex", ""},

        // ---------------- C++17 语言 ----------------
        {"C++17", "语言", "结构化绑定 auto [a, b] = ...", "06_structured_binding"},
        {"C++17", "语言", "if constexpr", "07_if_constexpr"},
        {"C++17", "语言", "折叠表达式 (args + ...)", "08_fold_expression"},
        {"C++17", "语言", "类模板实参推导 CTAD", "stage1_core/10_class_template"},
        {"C++17", "语言", "inline 变量", ""},
        {"C++17", "语言", "嵌套命名空间 a::b::c", ""},
        {"C++17", "语言", "属性 [[nodiscard]] / [[maybe_unused]] / [[fallthrough]]", ""},
        {"C++17", "语言", "保证拷贝省略（返回值强制 RVO）", ""},
        {"C++17", "语言", "auto 作非类型模板参数", ""},

        // ---------------- C++17 标准库 ----------------
        {"C++17", "标准库", "optional", "09_optional"},
        {"C++17", "标准库", "variant", "10_variant"},
        {"C++17", "标准库", "any", "11_any"},
        {"C++17", "标准库", "string_view", "12_string_view"},
        {"C++17", "标准库", "filesystem", "13_filesystem"},
        {"C++17", "标准库", "并行算法 execution", ""},
        {"C++17", "标准库", "scoped_lock（一次锁多个 mutex）", "stage1_core/20_mutex"},
        {"C++17", "标准库", "shared_mutex 读写锁", ""},
        {"C++17", "标准库", "apply / make_from_tuple", "16_tuple"},
        {"C++17", "标准库", "invoke / not_fn", ""},
        {"C++17", "标准库", "clamp / gcd / lcm", ""},
        {"C++17", "标准库", "byte / as_const", ""},
    };

    string last_version, last_category;
    for (const auto& f : table)
    {
        if (f.version != last_version)
        {
            cout << "\n========== " << f.version << " ==========\n";
            last_version = f.version;
            last_category.clear();
        }
        if (f.category != last_category)
        {
            cout << "  【" << f.category << "】\n";
            last_category = f.category;
        }
        cout << "    - " << f.name;
        if (!f.where.empty()) cout << "   -> " << f.where;
        cout << '\n';
    }

    cout << "\n本阶段 24 节的归属：\n"
         << "  补 C++11/14 基础：02-05（推导、nullptr、constexpr）、17-22（function/bind/move/enable_if/traits）\n"
         << "  纯 C++17 新库：06-16（结构化绑定、if constexpr、折叠、optional/variant/any/string_view/filesystem/chrono/array/tuple）\n"
         << "  老特性复习：23（async/future）、24（STL 算法进阶）\n";
    return 0;
}
