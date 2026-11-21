// Candidate for 0x0082BE50 Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxMat34>>::VariableSetPool

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

namespace Multithreading {

}

namespace Physics {
class VariableSetPool {
public:
    VariableSetPool(unsigned int capacity);
    bool Grow(unsigned int count);
    std::vector<void*> unk00;
    std::vector<unsigned int> unk10;
    int unk20;
    Multithreading::Mutex mutex24;
};
}

// FUNCTION: 0x0082BE50
Physics::VariableSetPool::VariableSetPool(unsigned int capacity)
    : unk00(0), unk10(0), unk20(0), mutex24(false, 0)
{
    if (capacity > 0) {
        Grow(capacity);
    }
}
