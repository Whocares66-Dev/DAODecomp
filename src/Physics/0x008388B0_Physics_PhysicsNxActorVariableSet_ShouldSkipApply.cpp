#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)
namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
template<> basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
}

namespace Physics {

class ActorBody {
public:
    virtual void vf00();
    virtual void* vf04();
};

class ActorLink {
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
    virtual ActorBody* vf48();
};

class PhysicsSub {
public:
    virtual void vf0();
    virtual void vf4();
    virtual std::wstring* vf8();
};

void* __cdecl GetActorOwner(NxActor* obj);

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
    NxActor* unk4;
    VariableSetValues vals;
    bool unk38;
    bool unk39;
};

}

// FUNCTION: 0x008388B0
template<> bool Physics::PhysicsNxActorVariableSet<NxVec3>::ShouldSkipApply()
{
    if (unk4->isDynamic()) {
        return false;
    }
    std::wstring s;
    Physics::ActorLink* owner = (Physics::ActorLink*)Physics::GetActorOwner(unk4);
    if (owner != 0) {
        if (owner->vf48() != 0) {
            void* x = 0;
            if (owner->vf48()->vf04() != 0) {
                x = owner->vf48()->vf04();
                std::wstring* src = ((Physics::PhysicsSub*)((char*)x + 8))->vf8();
                s = *src;
            }
        }
    }
    return true;
}
