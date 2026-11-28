#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include <string>
#include <xmmintrin.h>
#include "SEffectsHolder.h"
#include "CRules.h"
#include "CGameObject.h"
#include "CCCreatureStats.h"
namespace Math
{
struct Vector4f
{
    union {
        __m128 value;
        struct
        {
            float x, y, z, w;
        };
    };
    Vector4f() : x(0), y(0), z(0)
    {
    }
};
} // namespace Math
struct Vector3
{
    union {
        __m128 value;
        struct
        {
            float x, y, z, w;
        };
    };
    Vector3() : x(0), y(0), z(0)
    {
    }
};
template <> std::basic_string<wchar_t>::basic_string();
template <> std::basic_string<wchar_t>::~basic_string();
class CAppearance
{
  public:
    char pad[0x50];
    unsigned char gender;
    char pad51[7];
    unsigned short appearanceType, originalAppearanceType;
    bool unk5c;
    unsigned short GetOriginalAppearanceType() const
    {
        return originalAppearanceType;
    }
    unsigned short GetAppearanceType() const
    {
        return appearanceType;
    }
    unsigned char GetGender() const
    {
        return gender;
    }
    unsigned char GetModelKind(unsigned char);
    static bool __cdecl IsCombatHumanoid(int);
    void CopyFrom(const void *);
};
class AnimBase
{
  public:
    char pad[0x160];
    void (*callback)();
    int callbackArg;
    bool SetPosition(Math::Vector4f *);
    bool SetFacingFromDirection(Vector3 *, bool);
    static bool __cdecl LoadAppearanceTree(AnimBase *, int, int, unsigned int, unsigned char, unsigned char,
                                           unsigned char);
    void LoadTransitionMap(void *);
};

class ItemLocation
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual class CCObject *GetItemByIndex(unsigned int);
    int GetItemCount();
};
class MovementController
{
  public:
    void SetAppearanceType(unsigned short, unsigned char);
    void CreateAnimController(void *, AnimBase *, unsigned char);
    char pad[0x1b0];
};
class LookAt
{
  public:
    void Enable();
    void ResetToNeutralNoRestart();
    void StartPartClips();
};
class PortraitRenderer
{
  public:
    void Render(bool, bool, bool);
};
class SaveLoadProxy
{
  public:
    char pad[0x181];
    char unk181;
};
class CClientExoApp
{
  public:
    char pad[0x150];
    SaveLoadProxy *saveLoadProxy;
    int GetGameMode();
};
extern CClientExoApp *g_clientExoApp;
extern CRules *g_rules;
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder
{
  public:
    virtual void unkSlot29();
    virtual void unkSlot30();
    virtual void unkSlot31();
    virtual void unkSlot32();
    virtual void unkSlot33();
    virtual void unkSlot34();
    virtual void unkSlot35();
    virtual void unkSlot36();
    virtual void unkSlot37();
    virtual void unkSlot38();
    virtual void unkSlot39();
    virtual void *GetArea();
    virtual void unkSlot41();
    virtual void unkSlot42();
    virtual void unkSlot43();
    virtual void Play(int, float, float, unsigned char);
    virtual void unkSlot45();
    virtual void unkSlot46();
    virtual void unkSlot47();
    virtual void unkSlot48();
    virtual void unkSlot49();
    virtual void unkSlot50();
    virtual void unkSlot51();
    virtual void unkSlot52();
    virtual void unkSlot53();
    virtual void unkSlot54();
    virtual void unkSlot55();
    virtual void unkSlot56();
    virtual void unkSlot57();
    virtual void unkSlot58();
    virtual void unkSlot59();
    virtual void unkSlot60();
    virtual void unkSlot61();
    virtual void unkSlot62();
    virtual void unkSlot63();
    virtual void unkSlot64();
    virtual void unkSlot65();
    virtual void unkSlot66();
    virtual void unkSlot67();
    virtual void unkSlot68();
    virtual void unkSlot69();
    virtual void unkSlot70();
    virtual void unkSlot71();
    virtual void unkSlot72();
    virtual void unkSlot73();
    virtual void unkSlot74();
    virtual void unkSlot75();
    virtual void unkSlot76();
    virtual void unkSlot77();
    virtual void unkSlot78();
    virtual void unkSlot79();
    virtual void unkSlot80();
    virtual void unkSlot81();
    virtual void unkSlot82();
    virtual void unkSlot83();
    virtual void unkSlot84();
    virtual void unkSlot85();
    virtual void unkSlot86();
    virtual void unkSlot87();
    virtual void unkSlot88();
    virtual void unkSlot89();
    virtual void unkSlot90();
    virtual void unkSlot91();
    virtual void unkSlot92();
    virtual void unkSlot93();
    virtual void unkSlot94();
    virtual void unkSlot95();
    virtual void unkSlot96();
    virtual void unkSlot97();
    virtual void unkSlot98();
    virtual void unkSlot99();
    virtual void unkSlot100();
    virtual void unkSlot101();
    virtual void unkSlot102();
    virtual void unkSlot103();
    virtual void unkSlot104();
    virtual void unkSlot105();
    virtual void unkSlot106();
    virtual void unkSlot107();
    virtual void unkSlot108();
    virtual void unkSlot109();
    virtual void unkSlot110();
    virtual void unkSlot111();
    virtual void unkSlot112();
    virtual void unkSlot113();
    virtual void unkSlot114();
    virtual void unkSlot115();
    virtual int IsDead();
    char pad78[0xa8];
    char position[16];
    char orientation[16];
    char pad140[0x70];
    char ground[16];
    void SetPosition(Math::Vector4f *, bool);
    void SetOrientation(__m128 *);
    void RefreshGroundCache();
    void UpdateRoom();
    void SetModelFlag0x80(unsigned char);
    int GetNextAnimation();
    void ReplayEffectAnimation(unsigned char);
};
struct MovementInfo
{
    Math::Vector4f position, orientation, ground;
    int unk30;
    void *area;
    int unk38;
};
class CCCreature : public CCObject
{
  public:
    char pad1c0[0x78c - 0x1c0];
    PortraitRenderer *portrait;
    char pad790[0x7b0 - 0x790];
    CAppearance *appearance;
    bool modelBuildAllowed;
    char pad7b5[0x7c4 - 0x7b5];
    SmartData::Attribute<CCCreatureStats *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        stats;
    char pad7d4[0x988 - 0x7d4];
    std::wstring soundSet;
    char pad9a4[0xa30 - 0x988 - sizeof(std::wstring)];
    MovementController movement;
    SmartData::Attribute<ItemLocation *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        equipment;
    bool BuildModel(CAppearance *, char, unsigned char, bool);
    unsigned char ReapplyGoreThreshold(CAppearance *);
    static void OnModelLoadedCallback();
    void ForScript_SetSoundSet(std::wstring *, bool);
    unsigned char GetGender();
    bool IsInCombat();
    void SetCombatTrees(int);
    void UpdateSelectionRing(bool);
    void RebuildPhysicsAtPosition();
    void UpdateCoarseSelectionActor();
    void MarkPlacementDirty(bool);
    static void CreateMeleeRings();
    bool ForScript_IsHumanoid();
    void RefreshWeaponStyleTrees();
    void AddWeaponAnimationTrees(int);
    void UpdateWeaponTrees(int, int);
    void SetBodyOverlayWeightSlot0(float);
    static float s_wieldBodyOverlayWeight;
    void SetBodyOverlayWeightSlot1(float);
    LookAt *GetLookAt();
    void ApplySavedPortraitSettings();
    void SetupMovementPath();
    bool ApplyGoreLevel(CAppearance *);
    void SetSoundMaterials(bool);
};
// FUNCTION: 0x006BDC70
bool CCCreature::BuildModel(CAppearance *input, char update, unsigned char rebuild, bool preserve)
{
    if (modelBuildAllowed && input)
    {
        AnimBase *anim = (AnimBase *)static_cast<SEffectsHolder *>(this)->GetAnimation();
        if (!anim)
            return false;
        Math::Vector4f pos;
        Vector3 dir;

        if (!preserve)
        {
            anim->SetPosition((Math::Vector4f *)position);
            anim->SetFacingFromDirection((Vector3 *)orientation, false);
            UpdateRoom();
            SetModelFlag0x80(1);
            pos.value = *(const __m128 *)position;
            dir.value = *(const __m128 *)orientation;
        }
        if (input->GetModelKind(0) != 1 && CAppearance::IsCombatHumanoid(input->GetAppearanceType()))
        {
            anim->callback = 0;
            anim->callbackArg = 0;
            rebuild |= ReapplyGoreThreshold(input);
            int id = CGameObject_data.Get();
            anim->callback = OnModelLoadedCallback;
            anim->callbackArg = id;
        }
        if (rebuild == 1)
        {
            if (input->unk5c == 1 && !preserve)
            {
                SetPosition(&pos, false);
                SetOrientation(&dir.value);
            }
            AnimBase *current = (AnimBase *)static_cast<SEffectsHolder *>(this)->GetAnimation();
            if (current)
            {
                unsigned int row = appearance->GetAppearanceType(), other = input->GetAppearanceType();
                AnimBase::LoadAppearanceTree(current, row, other, 0x500976ec, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0x367842f0, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0xeb48d02a, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0xde80b418, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0x75f492ec, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0x4375dac6, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0xd56e6e09, input->GetGender(),
                                             appearance->GetGender(), 1);
                std::wstring text;
                if (g_rules->GetString(2, other, 0xc351732a, &text))
                    current->LoadTransitionMap(&text);
                if (stats.Get())
                    ((CCCreatureStats *)stats.Get())->ReapplyAnimationTrees();
            }
        }
        appearance->CopyFrom(input);
        if (update)
        {
            unsigned short originalType = appearance->GetOriginalAppearanceType();
            unsigned short soundType = appearance->GetAppearanceType();
            if (originalType == soundType)
                ForScript_SetSoundSet(&soundSet, false);
            else
            {
                std::wstring text;
                if (g_rules->GetString(2, soundType, 0x1f6b90f1, &text))
                    ForScript_SetSoundSet(&text, false);
            }
            if (g_clientExoApp->GetGameMode() != 9)
            {
                static_cast<SEffectsHolder *>(this)->ApplyAllEffects(false);
                unsigned int count = ((ItemLocation *)equipment.Get())->GetItemCount();
                for (unsigned int i = 0; i < count; ++i)
                {
                    CCObject *item = ((ItemLocation *)equipment.Get())->GetItemByIndex(i);
                    if (item)
                        static_cast<SEffectsHolder *>(item)->ApplyAllEffects(false);
                }
            }
            movement.SetAppearanceType(appearance->appearanceType, GetGender());
            AnimBase *current = (AnimBase *)static_cast<SEffectsHolder *>(this)->GetAnimation();
            if (current)
            {
                MovementInfo info;
                info.area = 0;
                info.unk38 = 0;
                info.unk30 = 0;
                info.area = GetArea();
                info.position.value = *(const __m128 *)position;
                info.orientation.value = *(const __m128 *)orientation;
                RefreshGroundCache();
                info.ground.value = *(const __m128 *)ground;
                movement.CreateAnimController(&info, current, GetGender());
            }
            SetCombatTrees(IsInCombat());
            UpdateSelectionRing(true);
            RebuildPhysicsAtPosition();
            UpdateCoarseSelectionActor();
            MarkPlacementDirty(true);
            CreateMeleeRings();
            if (ForScript_IsHumanoid())
            {
                RefreshWeaponStyleTrees();
                AddWeaponAnimationTrees(0);
                UpdateWeaponTrees(0, 0);
                SetBodyOverlayWeightSlot0(s_wieldBodyOverlayWeight);
            }
        }
        if (!preserve)
        {
            if (!IsDead())
                GetLookAt()->Enable();
            else
                GetLookAt()->ResetToNeutralNoRestart();
            GetLookAt()->StartPartClips();
            Play(GetNextAnimation(), 1.0f, -1.0f, 1);
        }
        if (!g_clientExoApp->saveLoadProxy->unk181 && portrait)
        {
            ApplySavedPortraitSettings();
            portrait->Render(true, true, true);
        }
        SetupMovementPath();
        ApplyGoreLevel(input);
        SetSoundMaterials(preserve);
        SetBodyOverlayWeightSlot1(-1.0f);
        ReplayEffectAnimation(0);
    }
    return true;
}
