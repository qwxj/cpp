#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

template<typename T>
class stack
{
public:
    void push(const T& v){data_.push_back(v);}
    T pop()
    {
        if(data_.empty()) throw std::out_of_range("empty");
        T v = data_.back();
        data_.pop_back();
        return v;
    }

    bool emprt() const{return data_.emptr();}
    size_t size() const { return data_.size();}

private:
    vector<T> data_;
};


// 成员函数在类外定义：每个函数前面都要重复一遍 template 行
template <typename T>
class Box2 {
public:
    Box2(T v);
    T get() const;
private:
    T v_;
};

template <typename T>
Box2<T>::Box2(T v) : v_(v) {}

template <typename T>
T Box2<T>::get() const { return v_; }


// 成员函数模板：类参数 + 函数参数各一套
template <typename T>
class Wrapper {
public:
    explicit Wrapper(T v) : v_(v) {}
    template <typename U>
    U as() const { return static_cast<U>(v_); }
private:
    T v_;
};


// C++17 CTAD：有构造函数就能自动推导 T
template <typename T>
struct Pair2 {
    Pair2(T x, T y) : a(x), b(y) {}
    T a, b;
};


int main()
{

    stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    cout<<s.pop()<<" "<<s.size()<<endl;

    stack<string> ss;
    ss.push("hello");
    cout<<ss.pop()<<endl;

    try{
        stack<int> e;
        e.pop();
    }catch (const exception& ex)
    {
        cout<<ex.what()<<endl;
    }

    cout<<Box2<int>(7).get()<<endl;

    Wrapper<double> w{3.9};
    cout<<w.as<int>()<<endl;

    Pair2 p{1,2};
    cout<<p.a+p.b<<endl;
    return 0;
}