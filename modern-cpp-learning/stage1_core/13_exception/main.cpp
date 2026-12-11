// 13_exception : 异常处理
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;


class myError : public exception
{
    public:
        const char* what() const noexcept override
        {
            return "value out of range";
        }
};


struct Tracer
{
    string name;
    Tracer(string n): name(n)
    {
        cout<<" + "<<name<<endl;
    }
    ~Tracer()
    {
        cout<<" - "<<name<<endl;
    }

};


double divide(double a, double b)
{
    if(b == 0)
    {
        throw invalid_argument("divide by zero");
    }
    return a/b;
}

int parse(const string& s)
{
    if(s.empty())
    {
        throw myError();
    }
    return stoi(s);
}

void thrower()
{
    Tracer t("inside thrower");
    throw myError();
}

void safe_log(const string& s) noexcept
{
    cout<<"[log] "<<s<<endl;
}


int main()
{
    try
    {
        cout<<divide(6, 3)<<endl;
        cout<<divide(3,0)<<endl;
        cout<<"never here"<<endl;
    }catch(const invalid_argument& e)
    {
        cout<<"caught"<<e.what()<<endl;
    }

    try
    {
        cout<<parse("abc")<<endl;
    }
    catch(const myError& e)
    {
        cout<<"caught error:"<<e.what()<<endl;
    }
    catch(const exception& e)
    {
        cout<<"caught std: "<<e.what()<<endl;
    }

    try
    {
        throw 42;
    }
    catch(...)
    {
        cout<<"catch unknown"<<endl;
    }

    try
    {
        thrower();
    }
    catch(const exception& e)
    {
        cout<<"caught MyError: " << e.what() << endl;
    }

    safe_log("done");
    return 0;
}
