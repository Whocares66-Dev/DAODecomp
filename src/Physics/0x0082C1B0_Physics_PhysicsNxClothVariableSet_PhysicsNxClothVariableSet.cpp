#include "Physics/PhysicsNxClothVariableSet.h"  // verified class header (tools/adopt.py)
namespace Physics {
template <class T> class PhysicsNxClothVariableSet;

template <class T> class VariableSetPool {
public:
    T* Allocate();
    PhysicsNxClothVariableSet<float>* Create();
};


}

// FUNCTION: 0x0082C1B0
Physics::PhysicsNxClothVariableSet<float>* Physics::VariableSetPool<Physics::PhysicsNxClothVariableSet<float> >::Create()
{
    Physics::PhysicsNxClothVariableSet<float>* p = Allocate();
    if (p != 0) {
        p->Physics::PhysicsNxClothVariableSet<float>::PhysicsNxClothVariableSet();
    }
    return p;
}
