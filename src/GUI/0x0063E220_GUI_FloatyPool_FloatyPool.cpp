namespace std {
template<class T>
class vector {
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
    int pad[4];
};
}

namespace GUI {

class OffscreenIndicatorFloaty {
public:
    OffscreenIndicatorFloaty();
};

template <class T>
class FloatyPool {
public:
    FloatyPool(unsigned int n);
    bool Grow(unsigned int n);
    std::vector<T*> a;
    std::vector<T*> b;
    int unk20;
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x0063E220
template <>
FloatyPool<OffscreenIndicatorFloaty>::FloatyPool(unsigned int n)
    : a(0), b(0), unk20(0), mutex(false, 0)
{
    if (n > 0) {
        Grow(n);
    }
}

}
