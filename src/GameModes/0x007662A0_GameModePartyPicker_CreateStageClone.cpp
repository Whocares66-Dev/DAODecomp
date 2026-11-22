// Candidate for 0x007662A0 GameModePartyPicker::CreateStageClone.

namespace Graphics { class ISceneInstance; }
void* operator new(unsigned int size);
void operator delete(void* p);

#define LOCSTRING_GETTEXT_VOID
#include <LocString.h>
#include <CGameObject.h>

class TlkString : public LocString {};
class AnimBase;
class LookAt {
public:
    void Enable();
};

namespace SmartData {
template<> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:

    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    TlkString* Get();
};

}

class CCWayPoint {
public:
    int pad0;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> objectId;
};

__declspec(align(16)) class CAppearance {
public:
    CAppearance();
    virtual ~CAppearance();
    void CopyFrom(CAppearance* src);
    void SizeFromAprBase(unsigned short type);
    void SetSlotBaseItem(unsigned char slot, unsigned short baseItem);
    void SetSlotVariation(unsigned char slot, unsigned char variation);
    unsigned int GetModelKind(unsigned char original);
    char pad0[0x58 - 4];
    unsigned short appearanceType;
    unsigned short originalAppearanceType;
    char pad1[0x1ec - 0x5c];
};

class SEffectsHolder {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual AnimBase* GetAnimation();
};

class MovementController {
public:
    void SetAppearanceType(unsigned short appearanceType, unsigned char gender);
};

namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    char pad0[0x58 - 4];
};
}
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4(); virtual void vfF8(); virtual void vfFC();
    virtual void vf100();
    virtual void AddToScene(Graphics::ISceneInstance* scene);
    virtual void vf108(); virtual void vf10C(); virtual void vf110(); virtual void vf114();
    virtual void vf118(); virtual void vf11C(); virtual void vf120();
    virtual void SetCurrentHealth(int a, int b);
    virtual void vf128();
    virtual void SetMaxHealth(int a);
    virtual void vf130(); virtual void vf134(); virtual void vf138(); virtual void vf13C();
    virtual void vf140();
    virtual unsigned char SetModelLodLevel(int a);

    void ResetFade();
    bool CreateAnimBase(int arg);
    void SetUnavailableLevels(unsigned int mask);


};

class CCCreature : public CCObject {
public:
    CCCreature(int a, int b, int c);
    unsigned char GetGender();
    void SetIsPlayerCharacter(unsigned char v);
    int LoadAppearance(CAppearance* a, int b, int c, int d);
    LookAt* GetLookAt();
    void SetLookAtTarget(int id, int slot);
    void CreateCoarseSelectionActor();
    void ForScript_SetSoundSet(std::wstring* name, unsigned char flag);

    char pad1[0xd4 - 0x74];
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> name;
    char pad2[0x7b0 - 0xd8];
    CAppearance* appearance;
    char pad3[0x7d4 - 0x7b4];
    unsigned char isPlayerCharacter;
    char pad4[0x96c - 0x7d5];
    std::wstring soundSet;
    char pad5[0xa30 - 0x988];
    MovementController movementController;
    char pad6[0xd20 - 0xa31];
};

class GameModePartyPicker {
public:
    char pad0[0x84];
    Graphics::ISceneInstance* stageScene;
    char pad1[0xe0 - 0x88];
    CCWayPoint* scratchWaypoint;
    CCCreature* CreateStageClone(CCCreature* sourceCreature);
};

namespace GUI {
void __cdecl CopyEquipmentToPaperCreature(void* srcEquipment, void* prevEquipment, CCCreature* paperdollCreature);
}

__forceinline void* EquipmentFromAnimation(void* animation) {
    char* field = *(char**)(*(char**)((char*)animation + 0x18) + 4);
    return field ? field - 8 : 0;
}
// FUNCTION: 0x007662A0
CCCreature* GameModePartyPicker::CreateStageClone(CCCreature* sourceCreature)
{

    CCCreature* src = (CCCreature*)sourceCreature;
    CCCreature* creature = new CCCreature(-1, 0, 1);
    creature->ResetFade();
    CAppearance* initialAppearance = src->appearance;
    unsigned short appearanceType = initialAppearance->appearanceType;
    creature->movementController.SetAppearanceType(appearanceType, src->GetGender());
    creature->CreateAnimBase(src->appearance->GetModelKind(0));
    creature->SetUnavailableLevels(0xe);
    creature->SetModelLodLevel(0);
    CAppearance copy;
    CAppearance* appearance = src->appearance;
    copy.CopyFrom(appearance);
    if (copy.originalAppearanceType != 0) {
        copy.SizeFromAprBase(copy.originalAppearanceType);
    }
    copy.SetSlotBaseItem(5, 0xffff);
    copy.SetSlotVariation(5, 0xff);
    unsigned char playerCharacter = src->isPlayerCharacter;
    creature->SetIsPlayerCharacter(playerCharacter);
    creature->LoadAppearance(&copy, 0, 0, 0);
    creature->SetIsPlayerCharacter(0);
    LocString* loc = src->name.Get();
    const wchar_t* text = (const wchar_t*)loc->GetText();
    ((LocString*)creature->name.Get())->SetText(text);
    creature->name.NotifyObservers();
    creature->SetMaxHealth(1);
    creature->SetCurrentHealth(1, 1);
    creature->CreateCoarseSelectionActor();
    creature->GetLookAt()->Enable();
    creature->SetLookAtTarget(scratchWaypoint->objectId.Get(), 2);
    creature->ForScript_SetSoundSet(&src->soundSet, 0);
    creature->AddToScene(stageScene);
    AnimBase* a = src->GetAnimation();
    AnimBase* b = creature->GetAnimation();
    if (a == 0 || b == 0) {
        std::wstring tmp;
        tmp = *(std::wstring*)loc->GetText();
    } else {
        void* eq1 = EquipmentFromAnimation(a);
        void* eq2 = EquipmentFromAnimation(b);
        GUI::CopyEquipmentToPaperCreature(eq1, eq2, creature);
    }

    return creature;
}





