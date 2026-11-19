namespace std {
template <class T>
class vector {
public:
    int pad[4];
    vector(unsigned int count);
    ~vector();
};
}

namespace Multithreading {
class Mutex {
public:
    int pad[9];
    Mutex(bool recursive, int unused);
    ~Mutex();
};
}

namespace GUI {

class StatsFloaty {
public:
    StatsFloaty();
};

template <class T>
class FloatyPool {
public:
    FloatyPool(unsigned int n);
    bool Grow(unsigned int n);
    std::vector<T> items;
    std::vector<T> freeList;
    int count;
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x0063DE60
template <class T>
FloatyPool<T>::FloatyPool(unsigned int n)
    : items(0), freeList(0), count(0), mutex(false, 0)
{
    if (n > 0) {
        Grow(n);
    }
}

template class FloatyPool<StatsFloaty>;

}
