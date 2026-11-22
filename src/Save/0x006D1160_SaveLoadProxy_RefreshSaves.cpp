#pragma optimize("", off)
#define __forceinline __declspec(noinline) inline
#include "ECBase/ECString.h"
#undef __forceinline
#pragma optimize("", on)
#define STDWSTRING_H // ECString.h supplies the real std::wstring
#define LOCSTRING_GETTEXT_REF
#include <LocString.h>


__forceinline const wchar_t* StringData(const std::wstring& text) {
    if (text._Myres >= 8) return text.heap;
    return text.buffer;
}

// Local adapter retains the inlined derived-string construction used by this caller.
class SaveName : public std::wstring {
public:
    __forceinline SaveName(const wchar_t* s) : std::wstring(s) {}
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* capacity;
    __declspec(noalias) void InsertAt(T const& value, unsigned int index);
};
}

namespace SmartData {
template<class T> class NoMemberLookup;
template<class T> class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, template<class> class Lookup = NoMemberLookup,
         class Storage = InternalStorage, class Notification = ObserverNotification>
class Attribute {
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    virtual void Set(T value);
    T Get();
    T& GetRef();

    int unk4, unk8;
    T value;
};
}

class CCCreature;
class CCParty;
class CCCreatureStats;
class CCPlayer;

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    unsigned int GetHero();
};

class CCCreatureStats {
public:
    int GetClass();
};

class CCPlayer {
public:
    int ForScript_GetPlayTime();
};

class DateTimeLocalization {
public:
    static void __cdecl FormatElapsedTime(int seconds, ECBase::ECString* outString);
};

typedef SmartData::Attribute<int> IntAttr;
typedef SmartData::Attribute<ECBase::ECString> StringAttribute;

class SaveFileInfo {
public:
    char pad0[0x80];
    StringAttribute unk80;
    IntAttr unkA8;
    char padB8[0x130 - 0xb8];
    StringAttribute unk130;
    char pad158[0x180 - 0x158];
    SaveFileInfo(int slot, int saveType, unsigned int keyLow, unsigned int keyHigh, const ECBase::ECString& name);
};

typedef SmartData::Attribute<CCCreatureStats*> StatsAttr;
typedef ECBase::ECDynArray<SaveFileInfo*> SaveList;
class CCCreature {
public:
    char pad0[0x7c4];
    StatsAttr stats;
};

class SaveLoadProxy {
public:
    char pad0[0x6c];
    IntAttr nextManualSlot, nextAutoSlot, nextQuickSlot, nextPostCampaignSlot, mode;
    StringAttribute strBC, strE4, str10C;
    SmartData::Attribute<SaveList, SmartData::IndexedPointerMemberLookup> list134;

    void ClearSaves();
    void GatherSaves(int kind, int* outSlot);
    void RefreshSaves();
};

// FUNCTION: 0x006D1160
void SaveLoadProxy::RefreshSaves()
{
    ClearSaves();
    if (strBC.GetRef()._Mysize != 0) {
        nextManualSlot.Set(1);
        nextAutoSlot.Set(1);
        nextQuickSlot.Set(1);
        nextPostCampaignSlot.Set(1);
        if (strE4.GetRef()._Mysize != 0) {
            int slot = 0;
            GatherSaves(0, &slot);
            nextManualSlot.Set(slot);
            if (mode.Get() != 1) {
                slot = 0;
                GatherSaves(1, &slot);
                nextAutoSlot.Set(slot);
                slot = 0;
                GatherSaves(2, &slot);
                nextQuickSlot.Set(slot);
                slot = 0;
                GatherSaves(3, &slot);
                nextPostCampaignSlot.Set(slot);
            }
        }
        if (mode.Get() == 1) {
            SaveFileInfo* info = new SaveFileInfo(-1, 0, 0, 0, (const ECBase::ECString&)SaveName(L""));
            ECBase::ECString::Format(&info->unk80.GetRef(),
                                     (unsigned short*)StringData(LocString(0x52172).GetText()));
            if (g_clientExoApp->GetParty() != 0) {
                CClientExoApp* app = g_clientExoApp;
                unsigned int hero = g_clientExoApp->GetParty()->GetHero();
                CCCreature* creature = app->GetCreatureById(hero);
                if (creature != 0) {
                    CCCreatureStats* st = creature->stats.Get();
                    int cls = st->GetClass();
                    info->unkA8.GetRef() = cls;
                }
            }
            int secs = g_clientExoApp->player->ForScript_GetPlayTime();
            DateTimeLocalization::FormatElapsedTime(secs, &info->unk130.GetRef());
            list134.GetRef().InsertAt(info, 0);
        }
        list134.NotifyObservers();
    }
}
