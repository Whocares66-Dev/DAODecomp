namespace std {
template<class T> struct vector {
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[8];
};
}

class CCVisualEffect;

class CCVisualEffectPool {
public:
    CCVisualEffectPool(unsigned int n);
    bool Grow(unsigned int n);
    std::vector<void*> blocks;
    std::vector<CCVisualEffect*> slots;
    unsigned int inUse;
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x0079E6A0
CCVisualEffectPool::CCVisualEffectPool(unsigned int n)
    : blocks(0), slots(0), inUse(0), mutex(false, 0)
{
    if (n > 0)
        Grow(n);
}
