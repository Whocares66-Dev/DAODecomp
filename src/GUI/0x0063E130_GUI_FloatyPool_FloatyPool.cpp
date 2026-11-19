namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[6];
};
}

namespace GUI {

class ActionBarFloaty {
public:
    ActionBarFloaty();
};

template <class T>
class FloatyPool {
public:
    FloatyPool(unsigned int n);
    bool Grow(unsigned int n);
    std::vector<T> a;
    std::vector<T> b;
    int count;
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x0063E130
template <class T>
FloatyPool<T>::FloatyPool(unsigned int n)
    : a(0), b(0), count(0), mutex(false, 0)
{
    if (n > 0) {
        Grow(n);
    }
}

template class FloatyPool<ActionBarFloaty>;

}
