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
    int pad[3];
};
}

struct NxVec3 { float x, y, z; };

namespace Physics {
template<class T> class PhysicsNxActorVariableSet {
public:
    int unk0;
};

template<class T> class VariableSetPool {
public:
    VariableSetPool(unsigned int capacity);
    bool Grow(unsigned int count);
    std::vector<void*> unk0;
    std::vector<unsigned int> unk10;
    int unk20;
    Multithreading::Mutex mutex24;
};
}

// FUNCTION: 0x0082BFE0
Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxVec3> >::VariableSetPool(unsigned int capacity)
    : unk0(0), unk10(0), unk20(0), mutex24(false, 0)
{
    if (capacity > 0) {
        Grow(capacity);
    }
}
