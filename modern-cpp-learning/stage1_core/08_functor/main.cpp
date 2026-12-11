#include <iostream>
#include <algorithm>
#include <functional>
using namespace std;

struct Square
{
    int operator()(int x)const { return x*x;}
};

struct Adder
{
    int base;
    int operator()(int x) const{return x+base;}
};

struct Greater
{
    bool operator()(int a, int b) const {return a > b;}
};


int main()
{
    Square sq;
    Adder add10{10};
    cout<<sq(5)<<" "<<add10(5)<<endl;

    auto sq2 = [](int x){return x*x;};
    cout<<sq2(6)<<endl;

    cout<<plus<int>{}(2,3)<<" "<<greater<int>{}(2,3)<<" "<<less<int>{}(2,3)<<endl;

    vector<int> v{3,1,4,1,5};
    sort(v.begin(), v.end(), Greater{});
    for (int x : v) cout << x << ' ';
    cout << '\n';

    return 0;
}