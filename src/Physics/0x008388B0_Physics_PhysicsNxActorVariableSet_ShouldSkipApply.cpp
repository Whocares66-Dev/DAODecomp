struct NxVec3 { float x, y, z; };

namespace std {
class wstring {
public:
    int pad0[2];
    wchar_t buf[8];
    int pad1;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace Physics {

class PhysicsObject {
public:
    virtual void vf0();
    virtual void* vf4();
    virtual void vf8();
    virtual void vfC();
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
    virtual PhysicsObject* vf48();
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

class PhysicsSub {
public:
    virtual void vf0();
    virtual void vf4();
    virtual std::wstring* vf8();
};

void* __cdecl GetActorOwner(PhysicsObject* obj);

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
    PhysicsObject* unk4;
    VariableSetValues vals;
    bool unk38;
    bool unk39;
};

}

// FUNCTION: 0x008388B0
template<> bool Physics::PhysicsNxActorVariableSet<NxVec3>::ShouldSkipApply()
{
    if (unk4->vf74()) {
        return false;
    }
    std::wstring s;
    Physics::PhysicsObject* owner = (Physics::PhysicsObject*)Physics::GetActorOwner(unk4);
    if (owner != 0) {
        if (owner->vf48() != 0) {
            void* x = 0;
            if (owner->vf48()->vf4() != 0) {
                x = owner->vf48()->vf4();
                std::wstring* src = ((Physics::PhysicsSub*)((char*)x + 8))->vf8();
                s = *src;
            }
        }
    }
    return true;
}
