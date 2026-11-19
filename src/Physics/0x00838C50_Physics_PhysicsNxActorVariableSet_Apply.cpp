struct NxMat34;

namespace Physics {

class PhysicsNxActorTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(void* p);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34(void* p);
};

template<class T>
class PhysicsNxActorVariableSet {
public:
    virtual ~PhysicsNxActorVariableSet() {}
    bool ShouldSkipApply();
    void MuteErrors();
    void UnmuteErrors();
    void Apply();
    int unk4;
    char pad8[0x30];
    bool unk38;
    bool unk39;
};

}

// FUNCTION: 0x00838C50
void Physics::PhysicsNxActorVariableSet<NxMat34>::Apply()
{
    if (ShouldSkipApply()) {
        return;
    }
    MuteErrors();
    PhysicsNxActorTarget* target = (PhysicsNxActorTarget*)unk4;
    if (unk38) {
        target->vf34(&pad8);
    } else {
        target->vf14(&pad8);
    }
    UnmuteErrors();
}
