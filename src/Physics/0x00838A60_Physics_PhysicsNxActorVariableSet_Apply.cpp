struct NxVec3 { float x, y, z; };

namespace Physics {

class PhysicsNxActorTarget {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(NxVec3* in);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28(NxVec3* out);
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
};

template<class T>
class PhysicsNxActorVariableSet {
public:
    bool ShouldSkipApply();
    void MuteErrors();
    void UnmuteErrors();
    void Apply();
    virtual ~PhysicsNxActorVariableSet() {}
    int unk4;
    VariableSetValues vals;
    bool unk38;
    bool unk39;
};

}

// FUNCTION: 0x00838A60
template<> void Physics::PhysicsNxActorVariableSet<NxVec3>::Apply()
{
    if (!ShouldSkipApply()) {
        MuteErrors();
        NxVec3 v;
        ((PhysicsNxActorTarget*)unk4)->vf28(&v);
        v.x = vals.unk8 + v.x;
        v.y = vals.unkC + v.y;
        v.z = vals.unk10 + v.z;
        ((PhysicsNxActorTarget*)unk4)->vf18(&v);
        UnmuteErrors();
    }
}
