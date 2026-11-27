#include "CClientExoApp.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include <windows.h>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"

// From src/Game/0x00606F10_ControlledCreatureId.cpp
// FUNCTION: 0x00606F10
int ControlledCreatureId()
{
    if (g_clientExoApp == 0)
        return -1;
    return g_clientExoApp->GetControlledCreatureId();
}

// From src/Game/0x0069F330_ClampReach60.cpp
// FUNCTION: 0x0069F330
extern float DAT_00adef18;
float __stdcall ClampReach60(float value)
{
    double d;
    if (!(value < 60.0))
        d = DAT_00adef18;
    else
        d = value;
    return (float)d;
}

// From src/Game/0x006A0FA0_ApplyFacialHairColor.cpp
// Candidate for 0x006A0FA0 ApplyFacialHairColor.

namespace Math
{

}

// Virtual table stand-in: slots 0..27 unknown, slot 28 (+0x70) takes the name, slot 6 (+0x18) takes none.
class VT
{
public:
    virtual void* s0();
    virtual void* s1();
    virtual void* s2();
    virtual void* s3();
    virtual void* s4();
    virtual void* s5();
    virtual void* s6();
    virtual void* s7();
    virtual void* s8();
    virtual void* s9();
    virtual void* s10();
    virtual void* s11();
    virtual void* s12();
    virtual void* s13();
    virtual void* s14();
    virtual void* s15();
    virtual void* s16();
    virtual void* s17();
    virtual void* s18();
    virtual void* s19();
    virtual void* s20();
    virtual void* s21();
    virtual void* s22();
    virtual void* s23();
    virtual void* s24();
    virtual void* s25();
    virtual void* s26();
    virtual void* s27();
    virtual void* s28(void* name);
};

struct Stage {
    char pad0[4];
    VT* b;
};

struct Model {
    char pad0[0x18];
    Stage* stage;
};

// FUNCTION: 0x006A0FA0
void __cdecl ApplyFacialHairColor(void* creature, void* model, void* name, void* block)
{
    static ECBase::ECString s_facialHairColourParamName(L"g_vFacialHairColour");
    VT* c = (VT*)((Model*)model)->stage->b->s28(name);
    if (c != 0) {
        void* v
            = ((Graphics::MaterialObjectInstance*)c->s6())->GetVector4Parameter((void*)&s_facialHairColourParamName);
        if (v != 0) {
            ((Math::VectorUA4f*)v)->Math::VectorUA4f::VectorUA4f((char*)block + 0x4c);
            return;
        }
        ((Graphics::MaterialObjectInstance*)c->s6())
            ->SetParameter(s_facialHairColourParamName, *(const Math::VectorUA4f*)((char*)block + 0x4c), false);
    }
}

// From src/Game/0x006A1090_FindEquipmentPartNode.cpp
class CAppearance
{
public:
    void EquipmentPartName(ECBase::ECString* out, unsigned char part);
};

class ModelNode
{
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
    virtual ModelNode* FindNode(const ECBase::ECString* name);
};

struct Holder {
    int unk0;
    ModelNode* model; // +0x04
};

struct ModelRef {
    int pad0[6];
    Holder* holder; // +0x18
};

// FUNCTION: 0x006A1090
ModelNode* FindEquipmentPartNode(CAppearance* app, ModelRef* obj, unsigned char part)
{
    struct ChestName {
        int pad[7];
    };
    static ChestName s_chestNodeNames[3];
    ECBase::ECString name;
    ModelNode* node = 0;
    if (obj != 0 && obj->holder->model != 0) {
        app->EquipmentPartName(&name, part);
        if (name.size() != 0) {
            if (((ECBase::ECString*)&name)->operator==(L"<chest>")) {
                ECBase::ECString* p = (ECBase::ECString*)s_chestNodeNames;
                unsigned i = 0;
                do {
                    node = obj->holder->model->FindNode(p);
                    if (node != 0)
                        break;
                    i += 0x1c;
                    p += 1;
                } while (i < 0x54);
            } else {
                node = obj->holder->model->FindNode(&name);
            }
        }
    }
    return node;
}

// From src/Game/0x006A1240_LoadWeaponAndApplyTint.cpp
// Stand-in declarations for LoadWeaponAndApplyTint (0x006A1240)

class AnimBaseWield
{
public:
    char pad0[0x10];
    unsigned char unk10;
    bool LoadWeapon(void* a2, int slot, void* a5, void* a5b, void* a6);
    bool ApplyWeaponTint(void* tint, int slot);
};

// FUNCTION: 0x006A1240
bool __cdecl LoadWeaponAndApplyTint(void* animBase, void* a2, void* tint, int slot, void* a5, void* a6)
{
    bool r = false;
    if (animBase != 0 && (((AnimBaseWield*)animBase)->unk10 & 2) != 0) {
        r = ((AnimBaseWield*)animBase)->LoadWeapon(a2, slot, a5, a5, a6);
        if (r == true) {
            ((AnimBaseWield*)animBase)->ApplyWeaponTint(tint, slot);
        }
    }
    return r;
}

// From src/Game/0x006AD2A0_FindInListByAttribute0x58.cpp
extern "C" void __cdecl _invalid_parameter_noinfo();

class EffectGUIInfo
{
public:
    int pad0[0x58 / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        unk58;
};

// FUNCTION: 0x006AD2A0
EffectGUIInfo* __cdecl FindInListByAttribute0x58(int id, ECBase::ECDynArray<EffectGUIInfo*>* list)
{
    for (unsigned i = 0; i < list->size(); ++i) {
        if ((*list)[i]->unk58.Get() == id)
            return (*list)[i];
    }
    return 0;
}

// From src/Game/0x0073D540_RandomSymmetric.cpp
// Candidate for 0x0073D540 RandomSymmetric. Check: python tools/daocheck.py <this file>

extern unsigned int g_randomSymmetricSeed;

// FUNCTION: 0x0073D540
int RandomSymmetric(int n)
{
    g_randomSymmetricSeed = g_randomSymmetricSeed * 0x343fd + 0x269ec3;
    int r = (int)((g_randomSymmetricSeed >> 0x10) & 0x7fff);
    return r % (n * 2) - n;
}
