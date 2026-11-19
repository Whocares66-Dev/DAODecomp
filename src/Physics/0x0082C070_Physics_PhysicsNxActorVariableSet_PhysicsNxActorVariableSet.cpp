namespace Physics {

template <class T>
class VariableSetPool {
public:
    static void* Allocate();
};

class PhysicsNxActorVariableSet {
public:
    PhysicsNxActorVariableSet() : unk4(0), unk14(false), unk15(false) {}
    virtual ~PhysicsNxActorVariableSet() {}
    int unk4;
    char pad8[0xc];
    bool unk14;
    bool unk15;
};

}

// FUNCTION: 0x0082C070
Physics::PhysicsNxActorVariableSet* Physics_PhysicsNxActorVariableSet_Create()
{
    Physics::PhysicsNxActorVariableSet* p =
        (Physics::PhysicsNxActorVariableSet*)Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet>::Allocate();
    if (p != 0) {
        p->Physics::PhysicsNxActorVariableSet::PhysicsNxActorVariableSet();
    }
    return p;
}
