struct NxQuat { float x, y, z, w; };

extern bool g_physicsReportErrors;

namespace Physics {

class PhysicsNxActorTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual bool vf74();
};

template<class T>
class PhysicsNxActorVariableSet {
public:
    void UnmuteErrors();
    virtual ~PhysicsNxActorVariableSet() {}
    PhysicsNxActorTarget* unk4;
    char pad8[0x10];
    char unk18;
    char unk19;
};

}

// FUNCTION: 0x00838A00
void Physics::PhysicsNxActorVariableSet<NxQuat>::UnmuteErrors()
{
    if (!unk4->vf74() && unk19 != 0) {
        g_physicsReportErrors = true;
    }
}
