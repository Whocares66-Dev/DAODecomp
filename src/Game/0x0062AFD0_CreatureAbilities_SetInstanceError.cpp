// Candidate for 0x0062AFD0 CreatureAbilities::SetInstanceError.

namespace SmartData {
struct Attribute {
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void Set(int value);
};
}

class AbilityInstance {
public:
    char pad0[0x78];
    SmartData::Attribute isError;
    char pad1[0x88 - 0x7c];
    SmartData::Attribute error;
};

class CreatureAbilities {
public:
    void* FindInstance(int abilityId, void* itemTag);
    void SetInstanceError(int abilityId, int errorStrRef, void* itemTag);
};

// FUNCTION: 0x0062AFD0
void CreatureAbilities::SetInstanceError(int abilityId, int errorStrRef, void* itemTag)
{
    AbilityInstance* inst = (AbilityInstance*)FindInstance(abilityId, itemTag);
    if (inst != 0) {
        inst->isError.Set(errorStrRef != -1);
        inst->error.Set(errorStrRef);
    }
}
