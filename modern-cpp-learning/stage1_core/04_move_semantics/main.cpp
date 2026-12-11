#include <iostream>


class Buffer
{
public:
    Buffer(int size) : size_(size), data_(new int[size])
    {
        for(int i=0;i<size_;i++)
        {
            data_[i] = i+1;
        }
        std::cout<<"普通构造函数:size="<<size_<<std::endl;
    }

    Buffer(const Buffer& other): size_(other.size_), data_(new int[other.size_])
    {
        for(int i=0;i<size_;i++)
        {
            data_[i] = other.data_[i];
        }
        std::cout<<"拷贝构造"<<std::endl;
    }

    Buffer(Buffer&& other) : size_(other.size_), data_(other.data_)
    {
        other.size_ = 0;
        other.data_ = nullptr;

        std::cout<<"移动构造"<<std::endl;
    }

    Buffer& operator=(Buffer&& other)
    {
        std::cout<<"移动赋值"<<std::endl;
        if(this != &other)
        {
            delete[] data_;

            size_ = other.size_;
            data_ = other.data_;

            other.size_ = 0;
            other.data_ = nullptr;
        }

        return *this;
    }

    Buffer& operator=(const Buffer& other)
    {
        std::cout << "拷贝赋值\n";

        if (this != &other)
        {
            int* new_data = new int[other.size_];

            for (int i = 0; i < other.size_; ++i)
            {
                new_data[i] = other.data_[i];
            }

            delete[] data_;

            data_ = new_data;
            size_ = other.size_;
        }

        return *this;
    }


    ~Buffer()
    {
        delete[] data_;
        std::cout<<"析构函数:"<<size_<<std::endl;
    }

    void print()
    {
        std::cout<<"size:"<<size_<<" "<<"data="<<data_<<std::endl;
    }
private:
    int size_;
    int* data_;
};


int main(int args, int* argv)
{

    Buffer a(5);
    Buffer b = std::move(a);

    std::cout << "移动后：\n";
    a.print();
    b.print();

    std::cout << "\n执行 a = b：\n";
    a = b;

    a.print();
    b.print();

    // std::cout << "------ 创建 a ------\n";
    // Buffer a(5);

    // std::cout << "\n------ 拷贝构造 b ------\n";
    // Buffer b(a);

    // std::cout << "\n------ 移动构造 c ------\n";
    // Buffer c(std::move(a));


    // std::cout << "\n------ 移动赋值实验 ------\n";

    // Buffer x(5);
    // Buffer y(10);

    // std::cout << "\n移动赋值前：\n";
    // std::cout << "x: ";
    // x.print();

    // std::cout << "y: ";
    // y.print();

    // std::cout << "\n执行移动赋值：\n";
    // y = std::move(x);

    // std::cout << "\n移动赋值后：\n";
    // std::cout << "x: ";
    // x.print();

    // std::cout << "y: ";
    // y.print();


    // std::cout << "\n------ 查看对象 ------\n";
    // std::cout << "a: ";
    // a.print();

    // std::cout << "b: ";
    // b.print();

    // std::cout << "c: ";
    // c.print();

    return 0;
}