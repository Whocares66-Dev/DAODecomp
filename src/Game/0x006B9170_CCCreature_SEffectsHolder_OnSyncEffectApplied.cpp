// Candidate for 0x006B9170 CCCreature::SEffectsHolder_OnSyncEffectApplied.

#include "CGameObject.h"

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const char* text);
    ~wstring();
};
}

class CDataArrays {
public:
    int GetInteger(unsigned int index);
    void SetFlag(unsigned int index, int value);
};

class AnimBase {
public:
    char pad0[0xe8];
    unsigned char easePositionFlag;
    unsigned char easeYawFlag;
    unsigned char unkEA;
};

class Record {
public:
    char pad0[0x14];
    float dwarfOffset;
};

class SyncAlign {
public:
    int pad0[3];
    Record* record;
    void SetDwarfOffsetFromTable(unsigned int tableId, int rowId, unsigned int creatureId);
};

class CCCreature;
class CGameEffect;

struct ObjectId { unsigned int value; };

class CClientExoApp {
public:
    CCCreature* GetCreatureById(ObjectId id);
};
extern CClientExoApp* g_clientExoApp;

class CCCreature : public CGameObject {
public:
    virtual void GetStrikePoint();
    virtual void SetFacingAngle();
    virtual void OnPositionChanged();
    virtual void OnOrientationChanged();
    virtual void InMeleeReach();
    virtual void LoadFromStruct();
    virtual void RemoveVisualEffects();
    virtual void vf90();
    virtual void ShouldShowInteractiveEffect();
    virtual void MeleeRingSpot();
    virtual void PersonalSpace();
    virtual void GetArea();
    virtual void RequestAILevelUpdate();
    virtual void IsInChunkedArea();
    virtual void UpdateControlledRoom();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);

    void SEffectsHolder_OnSyncEffectApplied(CGameEffect* effect);
    bool GetSyncTreeName(std::wstring& outName);
    void ApplyAnimationTree(int kind, const std::wstring& name, bool flag);
    void SetControllerInteractionCount(unsigned char count);
};

class CGameEffect {
public:
    virtual ~CGameEffect();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual int GetId();
    char pad4[0x3c];
    unsigned int creatorId;
    int unk44;
    char pad48[0x0c];
    CDataArrays data;
    bool IsHolderCreator(CGameEffect* effect);
    int GetAnimationId();
    int SyncPartner(CGameEffect* effect);
};

class CSSubActionHandler {
public:
    static void PlayEffectOneShotPlaced(CCCreature* creature, int placement, CGameEffect* effect);
};

class SEffectsHolder {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual AnimBase* GetAnimation();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void SEffectsHolder_OnSyncEffectApplied(CGameEffect* effect);

    __forceinline CCCreature* Owner() { return (CCCreature*)((char*)this - 0x70); }

    char pad0[0x3b0 - 4];
    unsigned char manualPlacement;      // this+0x3b0
    char pad1[0x6d4 - 0x3b1];
    SyncAlign syncAlign;                // this+0x6d4
};

// The callback receives the SEffectsHolder subobject at owner + 0x70.
// FUNCTION: 0x006B9170
void CCCreature::SEffectsHolder_OnSyncEffectApplied(CGameEffect* effect)
{
    SEffectsHolder* holder = reinterpret_cast<SEffectsHolder*>(this);
    CDataArrays* arrays = &effect->data;
    ObjectId id = { effect->creatorId };
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    std::wstring name("");
    if (creature)
    {
        int creatorId = creature->CGameObject_data.Get();
        int holderId = holder->Owner()->CGameObject_data.Get();
        if (creatorId != holderId && creature->GetSyncTreeName(name))
        {
            holder->Owner()->ApplyAnimationTree(1, name, false);
            arrays->SetFlag(1, 1);
        }
    }
    AnimBase* anim = holder->GetAnimation();
    if (anim != 0)
    {
        anim->easePositionFlag = 0;
        anim->easeYawFlag = 0;
        anim->unkEA = 0;
    }
    if (arrays->GetInteger(3) == 0)
    {
        CSSubActionHandler::PlayEffectOneShotPlaced(holder->Owner(), 0, effect);
    }
    else
    {
        int isHolder = ((CGameEffect*)this)->IsHolderCreator(effect);
        if (isHolder != 0)
        {
            Record* r = holder->syncAlign.record;
            SyncAlign* sync = &holder->syncAlign;
            if (r != 0)
            {
                r->dwarfOffset = 1.0f;
            }
            unsigned int partner = ((CGameEffect*)this)->SyncPartner(effect);
            int row = effect->unk44;
            sync->SetDwarfOffsetFromTable(0x65, row, partner);
        }
        int animId = effect->GetAnimationId();
        holder->Owner()->Play(animId, 1.0f, -2.0f, 1);
    }
    arrays->SetFlag(0, 1);
    int v = arrays->GetInteger(0);
    if (v == 1)
    {
        arrays->SetFlag(2, v);
        holder->Owner()->SetControllerInteractionCount(0);
        holder->manualPlacement = 1;
    }
}
