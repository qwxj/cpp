
#include <iostream>
#include <functional>
#include <vector>
#include <algorithm>
#include <string>
#include <memory>


using namespace std;

int main()
{
    int a = 1;

    auto f1 = [a](int x){ return x+a;};
    auto f2 = [&a](int x){return x+a;};
    auto f3 = [=]{return a;};            // 全部按值捕获
    auto f4 = [&]{return a;};            // 全部按引用捕获  
    auto f5 = [](int x){return x*2;};    // 不捕获

    std::cout<<f1(10)<<" "<<f3()<<" "<<f4()<<" "<<f5(10)<<std::endl;

    a=100;
    std::cout<<f1(1)<<" "<<f2(1)<<std::endl;

    auto counter = [n=0]() mutable { return ++n;};
    int c1 = counter();
    int c2 = counter();
    std::cout<<c1<<" "<<c2<<" "<<counter()<<std::endl;

    auto p = make_unique<int>(7);
    auto f6 = [q = std::move(p)] { return *q;};
    cout<<f6()<<" "<<(p == nullptr)<<'\n';

    auto twice = [](auto x){return x+x;};
    cout<<twice(3)<<' '<<twice(string("abc"))<<'\n';
    

    vector<int> v{2,1,3,4,5};
    sort(v.begin(), v.end(), [](int x, int y){return x>y;});
    for_each(v.begin(), v.end(), [](int x){cout<<x<<' ';});
    cout<<'\n';
    cout<<*find_if(v.begin(), v.end(), [](int x){return x<4;})<<'\n';

    function<int(int)> cb = [](int x){return x+1;};
    cout<<cb(41)<<'\n';

    return 0;

}