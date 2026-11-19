struct NxQuat { float x, y, z, w; };

namespace Physics {

template<class T>
class VariableSetPool {
public:
    static void* Allocate();
};

template<class T>
class PhysicsNxActorVariableSet {
public:
    PhysicsNxActorVariableSet() : unk4(0), unk18(0), unk19(0) {}
    virtual ~PhysicsNxActorVariableSet() {}
    int unk4;
    char pad8[0x10];
    char unk18;
    char unk19;
};

}

// FUNCTION: 0x0082BFC0
Physics::PhysicsNxActorVariableSet<NxQuat>* Physics_PhysicsNxActorVariableSet_NxQuat_Create()
{
    Physics::PhysicsNxActorVariableSet<NxQuat>* p =
        (Physics::PhysicsNxActorVariableSet<NxQuat>*)Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxQuat> >::Allocate();
    if (p != 0) {
        p->Physics::PhysicsNxActorVariableSet<NxQuat>::PhysicsNxActorVariableSet<NxQuat>();
    }
    return p;
}
