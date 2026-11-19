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
    int pad[7];
};
}

namespace Physics {
class VariableSetPool {
public:
    VariableSetPool(unsigned int capacity);
    bool Grow(unsigned int count);
    std::vector<int> unk00;
    std::vector<unsigned int> unk10;
    int unk20;
    Multithreading::Mutex mutex24;
};
}

// FUNCTION: 0x0082C120
Physics::VariableSetPool::VariableSetPool(unsigned int capacity)
    : unk00(0), unk10(0), unk20(0), mutex24(false, 0)
{
    if (capacity > 0) {
        Grow(capacity);
    }
}
