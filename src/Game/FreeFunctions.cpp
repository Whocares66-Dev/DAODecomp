#include "Graphics/IRenderableNode.h"
#include "Graphics/IBaseObject.h"
#include "CClientExoApp.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include <windows.h>
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "AnimBaseWield.h"
#include "EffectGUIInfo.h"
#include "Ability.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "SubActions.h"
#include "CAppearance.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "TintBlock.h"

class CCParty;

// From src/Game/0x00606F10_ControlledCreatureId.cpp
// FUNCTION: 0x00606F10
int __fastcall ControlledCreatureId(CCParty *)
{
    if (g_clientExoApp == 0)
        return -1;
    return g_clientExoApp->GetControlledCreatureId();
}

// From src/Game/0x0069F330_ClampReach60.cpp
// FUNCTION: 0x0069F330
extern const float DAT_00ADEF18;
float CCCreature::ClampReach60(float value)
{
    double d;
    if (!(value < 60.0))
        d = DAT_00ADEF18;
    else
        d = value;
    return (float)d;
}

// From src/Game/0x006A0FA0_ApplyFacialHairColor.cpp
// Candidate for 0x006A0FA0 ApplyFacialHairColor.

// FUNCTION: 0x006A0FA0
void __cdecl ApplyFacialHairColor(void *creature, void *model, void *name, void *block)
{
    static ECBase::ECString s_facialHairColourParamName(L"g_vFacialHairColour");
    Graphics::IRenderableNode *node = static_cast<AnimBase *>(model)->modelLods->currentModel->FindRenderableNodeByName(
        static_cast<const ECBase::ECString *>(name));
    if (node != 0)
    {
        void *v = static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())
                      ->GetVector4Parameter((void *)&s_facialHairColourParamName);
        if (v != 0)
        {
            ((Math::VectorUA4f *)v)->Math::VectorUA4f::VectorUA4f(&static_cast<TintBlock *>(block)->Colour(3));
            return;
        }
        static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())
            ->SetParameter(s_facialHairColourParamName, static_cast<TintBlock *>(block)->Colour(3), false);
    }
}

// From src/Game/0x006A1090_FindEquipmentPartNode.cpp
// Built at startup (0x00AD1310).
static ECBase::ECString s_chestNodeNames[3] = {L"ArmorM1", L"RobeM1", "ClothesM1"};

// FUNCTION: 0x006A1090
Graphics::IRenderableNode *FindEquipmentPartNode(CAppearance *app, AnimBase *obj, unsigned char part)
{
    ECBase::ECString name;
    Graphics::IRenderableNode *node = 0;
    if (obj != 0 && obj->modelLods->currentModel != 0)
    {
        app->EquipmentPartName(&name, part);
        if (name.size() != 0)
        {
            if (((ECBase::ECString *)&name)->operator==(L"<chest>"))
            {
                ECBase::ECString *p = s_chestNodeNames;
                unsigned i = 0;
                do
                {
                    node = obj->modelLods->currentModel->FindRenderableNodeByName(p);
                    if (node != 0)
                        break;
                    i += 0x1c;
                    p += 1;
                } while (i < 0x54);
            }
            else
            {
                node = obj->modelLods->currentModel->FindRenderableNodeByName(&name);
            }
        }
    }
    return node;
}

// From src/Game/0x006A1240_LoadWeaponAndApplyTint.cpp
// FUNCTION: 0x006A1240
bool __cdecl LoadWeaponAndApplyTint(void *animBase, void *a2, void *tint, int slot, void *a5, void *a6)
{
    bool r = false;
    if (animBase != 0 && (((AnimBaseWield *)animBase)->flags & 2) != 0)
    {
        r = ((AnimBaseWield *)animBase)->LoadWeapon(a2, slot, a5, a5, a6);
        if (r == true)
        {
            ((AnimBaseWield *)animBase)->ApplyWeaponTint(tint, slot);
        }
    }
    return r;
}

// From src/Game/0x006AD2A0_FindInListByAttribute0x58.cpp
extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x006AD2A0
EffectGUIInfo *__cdecl FindInListByAttribute0x58(int id, ECBase::ECDynArray<EffectGUIInfo *> *list)
{
    for (unsigned i = 0; i < list->size(); ++i)
    {
        if ((*list)[i]->a58.Get() == id)
            return (*list)[i];
    }
    return 0;
}

// From src/Game/0x0073D540_RandomSymmetric.cpp
// Candidate for 0x0073D540 RandomSymmetric. Check: python tools/daocheck.py
// <this file>

unsigned int g_randomSymmetricSeed;

// FUNCTION: 0x0073D540
int RandomSymmetric(int n)
{
    g_randomSymmetricSeed = g_randomSymmetricSeed * 0x343fd + 0x269ec3;
    int r = (int)((g_randomSymmetricSeed >> 0x10) & 0x7fff);
    return r % (n * 2) - n;
}

// From src/Game/0x0064A500_Commands_Start.cpp
class CommandTarget
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual int Slot2(void *a, void *b);
    virtual void Slot3(int a);
};

class Commands
{
  public:
    char pad0[0x6c];
    CommandTarget *target;

    int Start(void *a, void *b);
    void End(int a);
};

// FUNCTION: 0x0064A500
int Commands::Start(void *a, void *b)
{
    return target->Slot2(a, b);
}

// From src/Game/0x0064A510_Commands_End.cpp
// FUNCTION: 0x0064A510
void Commands::End(int a)
{
    target->Slot3(a);
}

// From src/Game/0x0075AD40_Ability_Ability.cpp
#include "Ability.h"

template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &value) throw() : InternalStorage<int>(value)
{
}

// FUNCTION: 0x0075AD40
Ability::Ability()
    : abilityId(0u), m068(0u), m078(0u), m088(0u), m098(false), m0A8(ECBase::ECString()), m0D0(ECBase::ECString()),
      m0F8(0u), m108(0u), m118(0.0f), m128(0.0f), m138(0.0f), m148(0.0f), m158((Ability *)0), m168(-1), m178(0),
      m188(-1), m198(-1), m1A8(0), type(-1), m1C8(-1), m1D8(-1), m1E8(-1), m1F8(0)
{
    AddNamedMember(L"ID", &abilityId);
    AddNamedMember(L"AbilityType", &m068);
    AddNamedMember(L"UseType", &m078);
    AddNamedMember(L"ShowInChargen", &m088);
    AddNamedMember(L"RequiresCombatTraining", &m098);
    AddNamedMember(L"Name", &m0A8);
    AddNamedMember(L"Icon", &m0D0);
    AddNamedMember(L"Conditions", &m0F8);
    AddNamedMember(L"ConditionMode", &m108);
    AddNamedMember(L"Cooldown", &m118);
    AddNamedMember(L"Cost", &m128);
    AddNamedMember(L"CostUpkeep", &m138);
    AddNamedMember(L"CostPerHit", &m148);
    AddNamedMember(L"PrereqAbility", &m158);
    AddNamedMember(L"PrereqAbilityID", &m168);
    AddNamedMember(L"PrereqLevel", &m178);
    AddNamedMember(L"PrereqAttributeID", &m188);
    AddNamedMember(L"PrereqAttributeValue", &m198);
    AddNamedMember(L"Speed", &m1A8);
    AddNamedMember(L"GUIType", &type);
    AddNamedMember(L"NameStrRef", &m1C8);
    if (false)
    {
        ECBase::ECString(L"unused");
    }
    AddNamedMember(L"DescStrRef", &m1D8);
    AddNamedMember(L"TooltipStrRef", &m1E8);
    AddNamedMember(L"Rank", &m1F8);
}

// From src/Game/0x007A3090_SubActions_WithinBand.cpp
#include <xmmintrin.h>
#include <math.h>

// FUNCTION: 0x007A3090
unsigned char SubActions::WithinBand(const Math::Vector4f *a, const Math::Vector4f *b, float p3, float p4)
{
    Math::Vector4f d;
    _mm_store_ps(&d.x, _mm_sub_ps(_mm_load_ps(&b->x), _mm_load_ps(&a->x)));
    float zero = 0.0f;
    float sum = d.y * d.y + d.x * d.x + zero * zero;
    volatile float t = (float)sqrt((double)sum);
    float s = t;
    double band = 0.05000000074505806;
    double lo = p4 - band;
    if (lo < 0.0)
    {
        lo = 0.0;
    }
    int ok = (lo <= s) ? 1 : 0;
    int res = (s <= p3 + band) ? 1 : 0;
    return res & ok;
}

// From src/Game/0x0075AA50_Ability_Ability.cpp
// FUNCTION: 0x0075AA50
Ability::~Ability()
{
}

// From src/Game/0x007C4AE0_IsObjectNearCameraFocus.cpp
// FUNCTION: 0x007C4AE0
bool __cdecl IsObjectNearCameraFocus(CCObject *obj)
{
    bool result = false;
    if (obj->visible == result)
    {
        goto done;
    }
    if (obj->GetCreature() != 0 && obj->GetCreature()->modelOnScreen == result)
    {
        goto done;
    }
    {
        CCArea *area = g_clientExoApp->GetControlledCreatureArea();
        if (area != 0 && area->chunkManager_658 != 0)
        {
            struct FocusPoint
            {
                float x, y, z, w;
            } v;
            *(__m128 *)&v = area->chunkManager_658->streamPoint.v;
            float d = Math::Vector4f::DistanceSquaredXY((float *)&v, &obj->position.x);
            result = d < 2500.0f;
        }
    }
done:
    return result;
}
