#include <intrin.h>
#include "SmartData/IAttribute.h"

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned Size() const {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }
    __forceinline T& operator[](unsigned i) {
        return i < Size() ? *CheckedElement(i) : s_default;
    }
    __forceinline const T& operator[](unsigned i) const {
        return i < Size() ? *CheckedElement(i) : s_default;
    }

private:
    __forceinline T* CheckedElement(unsigned i) const {
        if (i >= Size())
            _invalid_parameter_noinfo();
        _WriteBarrier();
        return first + i;
    }
};
}

class CCParty {
public:
    bool IsInCamp();
};

class CCCreature;
class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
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
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2A();
    virtual void vf2B();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    bool UpdatePortrait();
    void PlaySoundSet(unsigned int sound, float volume, bool flag);
};

class EclipseClock {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual double GetSeconds();
};

class EclipseGame {
public:
    char pad0[0xb4];
    EclipseClock* timer;
    static EclipseGame* Get();
};

class ObjectIDArrayMemberLookup;
namespace SmartData {
class InternalStorage;
class ObserverNotification;
template<class T, class Lookup, class Storage, class Notification> class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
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
    T& Get();
};
}

class GameModePartyPicker {
public:
    class StageEntry {
    public:
        unsigned int creature;      // +0
        CCCreature* clone;          // +4
        int state;                  // +8
        int sortKey;
        bool isLeader;
        int addAnimation;  // +0x14
        int removeAnimation;
        int addSound;      // +0x1c
        int removeSound;
        int slot;                   // +0x24
        void PlaceEffect();
        void RefreshTint();
    };

    char pad0[0xa2];
    short chosenCount;          // +0xa2
    char pad1[0xd8 - 0xa4];
    double lastSoundTime;       // +0xd8
    char pad2[0x124 - 0xe0];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> selectedPartyMember; // +0x124
    static float s_selectSoundCooldownSeconds;
    void SelectEntry(StageEntry* entry);
};

// FUNCTION: 0x00766040
void GameModePartyPicker::SelectEntry(StageEntry* entry)
{
    if (chosenCount < 4) {
        entry->state = 1;
        CCParty* party = g_clientExoApp->GetParty();
        if (!party->IsInCamp()) {
            unsigned creatureId = entry->creature;
            g_clientExoApp->GetCreatureById(creatureId)->UpdatePortrait();
        }
        entry->clone->Play(entry->addAnimation, 1.0f, -2.0f, true);
        EclipseGame* game = EclipseGame::Get();
        double now = game->timer->GetSeconds();
        if (now - lastSoundTime > GameModePartyPicker::s_selectSoundCooldownSeconds) {
            lastSoundTime = now;
            entry->clone->PlaySoundSet(entry->addSound, 1.0f, false);
        }
        entry->PlaceEffect();
        int i = 0;
        const ECBase::ECDynArray<unsigned int>& selected = selectedPartyMember.Get();
        for (; i < 4; ++i) {
            if (selected[i] == 0xffffffffu)
                break;
        }
        unsigned int creature = entry->creature;
        selectedPartyMember.Get()[i] = creature;
        selectedPartyMember.NotifyObservers();
        entry->slot = i;
        chosenCount++;
        entry->RefreshTint();
    }
}
