namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
private:
    int pad[4];
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
private:
    int pad[5];
};
}

class IconFloaty;

namespace GUI {
template <class T>
class FloatyPool {
public:
    FloatyPool(unsigned int n);
    bool Grow(unsigned int n);
private:
    std::vector<T*> first;
    std::vector<T*> second;
    int unk20;
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x0063E040
template <class T>
FloatyPool<T>::FloatyPool(unsigned int n)
    : first(0), second(0), unk20(0), mutex(false, 0)
{
    if (n > 0) {
        Grow(n);
    }
}

template class FloatyPool<IconFloaty>;
}
