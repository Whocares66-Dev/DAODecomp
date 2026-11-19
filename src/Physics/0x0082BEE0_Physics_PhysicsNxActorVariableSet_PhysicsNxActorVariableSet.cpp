struct NxMat34;

namespace Physics {

template<class T>
class VariableSetPool {
public:
    static void* Allocate();
};

struct VariableSetValues {
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    VariableSetValues() {
        unk34 = 0.0f;
        unk30 = 0.0f;
        unk2C = 0.0f;
        unk8 = 1.0f;
        unk18 = 1.0f;
        unk28 = 1.0f;
        unkC = 0.0f;
        unk10 = 0.0f;
        unk14 = 0.0f;
        unk1C = 0.0f;
        unk20 = 0.0f;
        unk24 = 0.0f;
    }
};

template<class T>
class PhysicsNxActorVariableSet {
public:
    PhysicsNxActorVariableSet() : unk4(0) {
        unk38 = false;
        unk39 = false;
    }
    virtual ~PhysicsNxActorVariableSet() {}
    int unk4;
    VariableSetValues vals;
    bool unk38;
    bool unk39;
};

}

// FUNCTION: 0x0082BEE0
Physics::PhysicsNxActorVariableSet<NxMat34>* Physics_PhysicsNxActorVariableSet_NxMat34_Create()
{
    Physics::PhysicsNxActorVariableSet<NxMat34>* p =
        (Physics::PhysicsNxActorVariableSet<NxMat34>*)Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxMat34> >::Allocate();
    if (p != 0) {
        p->Physics::PhysicsNxActorVariableSet<NxMat34>::PhysicsNxActorVariableSet();
    }
    return p;
}
