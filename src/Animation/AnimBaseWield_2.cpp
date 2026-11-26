#include "AnimModelLods.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"
#include <vector>

class AnimModel {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual void unkAC();
    virtual void unkB0();
    virtual void unkB4();
    virtual void unkB8();
    virtual void unkBC();
    virtual void unkC0();
    virtual void unkC4();
    virtual void unkC8();
    virtual void unkCC();
    virtual void unkD0();
    virtual void unkD4();
    virtual void unkD8();
    virtual void unkDC();
    virtual void unkE0();
    virtual void unkE4();
    virtual void unkE8();
    virtual void unkEC();
    virtual void unkF0();
    virtual void unkF4();
    virtual void unkF8();
    virtual void unkFC();
    virtual void unk100();
    virtual void unk104();
    virtual void unk108();
    virtual void unk10C();
    virtual void SetColorAlpha(const float* alpha);
};

template<> __declspec(noinline) void std::vector<void*>::_Tidy();



bool AnimBaseWield::SetWeaponTrailsEnabled(bool enabled)
{
    static std::vector<void*> s_nodeList;
}

// The atexit destructor thunk of the function-local static is compiled as its own COMDAT with no source line,
// so it is selected by its demangled name, not by a marker above a definition.

// From src/Animation/0x00A67080_AnimBaseWield_SetColorAlpha.cpp
// FUNCTION: 0x00A67080
void AnimBaseWield::SetColorAlpha(float a)
{
    AnimModelLods** p = weaponLods;
    int i = 2;
    do {
        if (*p != 0) {
            AnimModel* m = (AnimModel *)((*p)->currentModel);
            if (m != 0) {
                m->SetColorAlpha(&a);
            }
        }
        ++p;
        --i;
    } while (i != 0);
    AnimBase::SetColorAlpha(a);
}

// From src/Animation/0x00AD94D0_AnimBaseWield_WeaponTrails_NodeList_atexit.cpp
// FUNCTION: 0x00AD94D0 `AnimBaseWield::SetWeaponTrailsEnabled'::`2'::`dynamic atexit destructor for 's_nodeList''
