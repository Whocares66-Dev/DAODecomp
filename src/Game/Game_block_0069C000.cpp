#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

class CCParty {
public:
    CCParty(int playerId, unsigned int arg);
    void RegisterWithTokenManager();
    int EnsurePlotManager();
    char pad0[0x4b0];
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class Lookup, class Storage, class Notification> class Attribute {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void SetValue(T value);
    int pad4[3];
};
}

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
    int unk5C;
    int playerId;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrFloat64;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrBool74;
    __forceinline int GetPlayerId() const { return playerId; }
    CCParty* CreateParty(unsigned int arg);
};

class AnimBase;

class AnimBase {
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
    virtual unsigned char vf14(int index);
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects[sizeof(SEffectsHolder) / sizeof(int)];  // abstract subobject at 0x070
    int pad1[(0xB68 - 0x70 - sizeof(SEffectsHolder)) / 4];
    int lightSubsetIndex;    // 0xB68

    void SetLightSubsetIndex(int index);
};

class Effects {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void RemoveAllEffects();
};

class CCItem {
public:
    int pad0[0x70 / 4];
    Effects effects;
    static void RemoveAllEffectsCallback(void* item);
};

struct StringPairEntry {
    int kind;
    ECBase::ECString first;
    ECBase::ECString second;
    StringPairEntry& operator=(const StringPairEntry& source);
};

// From src/Game/0x0069D200_CCPlayer_CreateParty.cpp
// FUNCTION: 0x0069D200
CCParty* CCPlayer::CreateParty(unsigned int arg)
{
    CCParty* p = new CCParty(GetPlayerId(), arg);
    party = p;
    party->RegisterWithTokenManager();
    party->EnsurePlotManager();
    attrFloat64.SetValue(1.0f);
    attrBool74.SetValue(false);
    return party;
}

// From src/Game/0x0069E550_CCCreature_SetLightSubsetIndex.cpp
// FUNCTION: 0x0069E550
void CCCreature::SetLightSubsetIndex(int index)
{
    if (index != lightSubsetIndex)
    {
        AnimBase* anim = reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(effects)->GetAnimation());
        if (anim != 0)
        {
            if (anim->vf14(index))
            {
                lightSubsetIndex = index;
            }
        }
    }
}

// From src/Game/0x0069EC40_CCItem_RemoveAllEffectsCallback.cpp
// FUNCTION: 0x0069EC40
void CCItem::RemoveAllEffectsCallback(void* item)
{
    ((CCItem*)item)->effects.RemoveAllEffects();
}

// From src/Game/0x0069F7E0_StringPairEntry_operator.cpp
// FUNCTION: 0x0069F7E0
StringPairEntry& StringPairEntry::operator=(const StringPairEntry& source) {
    this->kind = source.kind;
    this->first = source.first;
    this->second = source.second;
    return *this;
}
