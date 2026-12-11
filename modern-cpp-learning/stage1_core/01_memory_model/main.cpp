
#include <iostream>

int global_num = 100;

void test()
{
    int a = 10;

    static int b = 20;

    int* p = new int(30);

    std::cout << "a = " << a << '\n';
    std::cout << "b = " << b << '\n';
    std::cout << "*p = " << *p << '\n';

    delete p;
}

int main()
{
    std::cout << "global_num = "
              << global_num << '\n';

    test();

    return 0;
}
