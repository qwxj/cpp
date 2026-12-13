// 13_filesystem : std::filesystem
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>
namespace fs = std::filesystem;
using namespace std;

int main()
{
    // ---------- 1. path：路径分解与拼接 ----------
    cout << "1 path 分解\n";
    fs::path p = "/data/logs/report.tar.gz";
    cout << "  full    : " << p.generic_string() << '\n';
    cout << "  filename: " << p.filename().generic_string() << '\n';
    cout << "  stem    : " << p.stem().generic_string() << '\n';
    cout << "  ext     : " << p.extension().generic_string() << '\n';
    cout << "  parent  : " << p.parent_path().generic_string() << '\n';

    fs::path dir = "fs_demo_dir";
    fs::path file = dir / "a.txt";                 // 用 / 拼接，跨平台
    cout << "  拼接结果: " << file.generic_string() << '\n';


    // ---------- 2. 创建目录与写文件 ----------
    cout << "2 创建\n";
    fs::remove_all(dir);                            // 清掉上次残留，保证输出稳定
    fs::create_directories(dir / "sub");            // 递归创建中间目录
    {
        ofstream of(file);
        of << "hello filesystem\n";
    }
    cout << "  sub 目录已创建: " << fs::exists(dir / "sub") << '\n';

    // ---------- 3. 查询属性 ----------
    cout << "3 查询\n";
    cout << "  exists(file)     : " << fs::exists(file) << '\n';
    cout << "  is_regular_file  : " << fs::is_regular_file(file) << '\n';
    cout << "  is_directory(dir): " << fs::is_directory(dir) << '\n';
    cout << "  file_size        : " << fs::file_size(file) << '\n';

    // ---------- 4. 遍历目录 ----------
    cout << "4 遍历\n";
    vector<string> names;
    for (const auto& entry : fs::directory_iterator(dir))     // 只一层
        names.push_back(entry.path().filename().generic_string());
    sort(names.begin(), names.end());                          // 顺序不保证，排序求稳定
    for (const auto& n : names) cout << "  " << n << '\n';

    // 递归遍历：recursive_directory_iterator，用法一样
    size_t count = 0;
    for (const auto& entry : fs::recursive_directory_iterator(dir))
        if (entry.is_regular_file()) ++count;
    cout << "  递归统计普通文件数: " << count << '\n';

    // ---------- 5. 重命名、复制、删除 ----------
    cout << "5 修改\n";
    fs::rename(file, dir / "b.txt");
    fs::copy_file(dir / "b.txt", dir / "c.txt");
    cout << "  重命名后 a.txt 存在? " << fs::exists(dir / "a.txt") << '\n';
    cout << "  复制后 c.txt 存在? " << fs::exists(dir / "c.txt") << '\n';
    fs::remove(dir / "c.txt");
    cout << "  删除 c.txt 后存在? " << fs::exists(dir / "c.txt") << '\n';

    // ---------- 6. 错误处理：异常版 vs error_code 版 ----------
    cout << "6 错误处理\n";
    try
    {
        fs::file_size("no_such_file");     // 抛 filesystem_error
    }
    catch (const fs::filesystem_error& e)
    {
        cout << "  抛异常版本捕获到 filesystem_error\n";
        cout << "  what() 前 30 字符: " << string(e.what()).substr(0, 30) << "...\n";
    }

    error_code ec;
    fs::file_size("no_such_file", ec);     // 不抛异常，把错误写进 ec
    cout << "  error_code 版本 出错? " << (ec ? 1 : 0)
         << "  value=" << ec.value() << '\n';

    // ---------- 7. 清理 ----------
    cout << "7 清理\n";
    fs::remove_all(dir);
    cout << "  清理后 dir 存在? " << fs::exists(dir) << '\n';

    cout << "\n结论：路径用 path + / 拼接，查询用 exists/is_*，遍历用 directory_iterator\n";

    
    return 0;
}
