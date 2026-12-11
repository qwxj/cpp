// 17_ringbuffer : 环形缓冲区
#include <iostream>
#include <string>
using namespace std;



template<typename T, size_t N>
class RingBuffer{
public:

// 迭代器：逻辑下标 0..size_-1，支持 range-for
    class iterator
    {
        public:
            iterator(RingBuffer* buf, size_t i) : buf_(buf), i_(i){}
            T& operator*(){return buf_->at(i_);}
            iterator& operator++() {++i_;return *this;}
            bool operator!=(const iterator& o) const{return i_ != o.i_;}
        private:
            RingBuffer* buf_;
            size_t i_;
    };

    bool push(const T& v)
    {
        if(full()) return false;
        data_[tail_] = v;
        tail_ = (tail_ + 1) % N;
        ++size_;
        return true;
    }

    bool pop(T& out)
    {
        if(empty()) return false;
        out = data_[head_];
        head_ = (head_ + 1) % N;
        --size_;
        return true;
    }

    T& at(size_t i){return data_[(head_+i)%N];}
    const T& at(size_t i) const {return data_[(head_+i)%N];}

    bool empty() const {return size_==0;}
    bool full() const {return size_ == N;}
    size_t size() const {return size_;}
    size_t capacity() const {return N;}

    iterator begin(){return iterator(this, 0);}
    iterator end() { return iterator(this, size_);}


private:
    T data_[N];       // 数据
    size_t head_ = 0; // 读位置
    size_t tail_ = 0; // 写位置
    size_t size_ = 0; // 当前元素个数
};

int main()
{
     RingBuffer<int, 4> rb;
    cout << "cap=" << rb.capacity() << " empty=" << rb.empty() << endl;

    rb.push(1);
    rb.push(2);
    rb.push(3);
    cout << "size=" << rb.size() << endl;

    int x = 0;
    rb.pop(x);
    cout << "pop=" << x << " size=" << rb.size() << endl;

    rb.push(4);
    rb.push(5);
    cout << "full=" << rb.full() << " size=" << rb.size() << endl;
    cout << "push 6 ok=" << rb.push(6) << "  // 满了，返回 false" << endl;

    cout << "遍历: ";
    for (int v : rb) cout << v << ' ';
    cout << endl;

    cout << "依次弹出: ";
    while (rb.pop(x)) cout << x << ' ';
    cout << endl;
    cout << "empty=" << rb.empty() << endl;

    // 换成 string 也能用：模板 + 定长数组，没有 new
    RingBuffer<string, 3> names;
    names.push("arm");
    names.push("base");
    for (const auto& s : names) cout << s << ' ';
    cout << endl;

    return 0;
}
