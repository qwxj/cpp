#include <iostream>
#include <memory>

void print_value(const std::unique_ptr<int>& ptr)
{
    if(ptr)
    {
        std::cout<<"address:"<<ptr.get()<<std::endl;
    }
}

int main(){
    auto ptr1 = std::make_unique<int>(100);
    std::cout<<"address1:"<<ptr1.get()<<std::endl;

    print_value(ptr1);
    auto ptr2 = std::move(ptr1);

    std::cout<<"address2:"<<ptr2.get()<<std::endl;

    std::cout<<"resst"<<std::endl;
    ptr2.reset();
    std::cout<<"ptr2"<<(ptr2 ? "有资源": "nullptr")<<std::endl;
    return 0;
}