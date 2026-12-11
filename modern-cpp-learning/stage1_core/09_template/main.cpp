#include <iostream>
#include <string>

using namespace std;

template<typename T>
T mymax(T a, T b){return a>b ? a: b;}

template <typename A, typename B>
auto add(A a, B b){return a+b;}

template<typename T, int N>
struct FixedArray
{
    T data[N];
    int size()const {return N;}
};

template <typename T = int>
struct Box
{
    T value;
};


int main()
{
    cout<<mymax(3,5)<<endl;
    cout<<mymax<double>(3,6.6)<<endl;
    cout<<mymax('a', 'b')<<endl;

    cout<<add(1, 2.5)<<endl;
    cout<<add(string("ab"), string("cd"))<<endl;

    FixedArray<int , 4> a{};
    a.data[0] = 7;
    cout<<a.size()<<" "<<a.data[0]<<endl;

    Box<> b{42};
    Box<string> s{"hi"};
    cout<<b.value<<" "<<s.value<<endl;

    return 0;

}

