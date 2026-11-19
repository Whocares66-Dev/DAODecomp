// Candidate for 0x00629430 AlertPool::AlertPool

namespace std {
template <class T>
struct vector {
    int pad[4];
    vector(unsigned int count);
    ~vector();
};
}

namespace Multithreading {
class Mutex {
public:
    int pad[2];
    Mutex(bool recursive, int unused);
    ~Mutex();
};
}

class Alert {
public:
    Alert();
};

class AlertPool {
public:
    std::vector<Alert*> items;
    std::vector<Alert*> freeList;
    int count;
    Multithreading::Mutex mutex;
    AlertPool(unsigned int initialCount);
    bool Grow(unsigned int count);
};

// FUNCTION: 0x00629430
AlertPool::AlertPool(unsigned int initialCount)
    : items(0), freeList(0), count(0), mutex(false, 0)
{
    if (initialCount > 0) {
        Grow(initialCount);
    }
}
