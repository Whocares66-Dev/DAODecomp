#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase { class ECString : public std::wstring { public: ECString(const wchar_t*); }; }
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class A=NoMemberLookup, class B=InternalStorage, class C=ObserverNotification> class Attribute {
public: int pad[4]; T Get();
};
}
namespace SmartData {
template<> class Attribute<ECBase::ECString> {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual unsigned int GetMemberId(void*);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    virtual void Set(const ECBase::ECString* value);
    ECBase::ECString* Get();
};
}
namespace GUI { class GUIManager { public: static GUIManager* Get(); void PlayGUISound(int, std::wstring*); }; }
class SaveGame;
class CClientExoApp {
public: int pad0[0x14c/4]; SaveGame* saveGame;
    bool BeginSave(int slot,int kind,void* name,unsigned int flag);
};
extern CClientExoApp* g_clientExoApp;
extern ECBase::ECString g_emptyString;
struct SaveGameMessage { int unk0; int slot; int kind; ECBase::ECString name; };
class SaveLoadProxy {
public:
    int pad0[0x5c/4];
    SmartData::Attribute<bool> savingEnabled;
    SmartData::Attribute<int> nextManualSlot, nextAutoSlot, nextQuickSlot, nextPostCampaignSlot;
    int pad1[(0x10c-0xac)/4]; SmartData::Attribute<ECBase::ECString> str10C;
    static bool CanSaveOrLoad(); void ChooseHeroAndRefreshSaves(); void SetMode(int);
    bool HandleMessage_SaveGameMessage(SaveGameMessage* message);
};
// FUNCTION: 0x006D1C60
bool SaveLoadProxy::HandleMessage_SaveGameMessage(SaveGameMessage* message)
{
    volatile bool done = false;
    int kind = message->kind;
    if (!CanSaveOrLoad() && kind != 3) return done;
    unsigned slot = message->slot;
    bool canSave = false;
    switch (kind) {
    case 0:
        {
            std::wstring s(L"Click");
            GUI::GUIManager::Get()->PlayGUISound(0x46, &s);
        }
        if ((int)slot < 0) slot = nextManualSlot.Get();
        canSave = slot <= 500 && savingEnabled.Get();
        break;
    case 1:
        ChooseHeroAndRefreshSaves();
        slot = nextAutoSlot.Get();
        if ((int)slot < 1) return done;
        if ((int)slot < 5) canSave = true;
        else { bool result = done; _ReadWriteBarrier(); return result; }
        break;
    case 2:
        {
            std::wstring s(L"Click");
            GUI::GUIManager::Get()->PlayGUISound(0x47, &s);
        }
        ChooseHeroAndRefreshSaves();
        slot = nextQuickSlot.Get();
        canSave = slot - 1 <= 0 && savingEnabled.Get();
        break;
    case 3:
        ChooseHeroAndRefreshSaves();
        slot = nextPostCampaignSlot.Get();
        if (slot - 1 <= 0) canSave = true;
        break;
    default: return false;
    }
    if (!canSave || g_clientExoApp == 0 || g_clientExoApp->saveGame == 0) return done;
    if (kind != 0) str10C.Set(&g_emptyString);
    ECBase::ECString* flag = str10C.Get();
    g_clientExoApp->BeginSave(slot, kind, &message->name, (unsigned int)flag);
    str10C.Set(&g_emptyString);
    SetMode(0);
    done = true;
    return done;
}
