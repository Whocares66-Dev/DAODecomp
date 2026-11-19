namespace std {
template <class T> class vector {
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
    int pad[2];
};
}

namespace Physics {
class PhysicsNxActorVariableSet_Unknown16;

template <class T> class VariableSetPool {
public:
    VariableSetPool(unsigned int capacity);
    bool Grow(unsigned int count);
    std::vector<int> a;
    std::vector<unsigned int> b;
    int unk20;
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x0082C090
Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet_Unknown16>::VariableSetPool(unsigned int capacity)
    : a(0), b(0), unk20(0), mutex(false, 0)
{
    if (capacity > 0) {
        Grow(capacity);
    }
}
