namespace Physics {
template <class T> class PhysicsNxClothVariableSet;

template <class T> class VariableSetPool {
public:
    T* Allocate();
    PhysicsNxClothVariableSet<float>* Create();
};

template <class T> class PhysicsNxClothVariableSet {
public:
    PhysicsNxClothVariableSet() { unk4 = 0; }
    virtual ~PhysicsNxClothVariableSet() {}
    int unk4;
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
