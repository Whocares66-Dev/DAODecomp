#include <stddef.h>
#include "SmartData/IAttribute.h"

extern "C" void __cdecl _invalid_parameter_noinfo();
class PartyTacticEntry;
class CScriptEvent;
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0; T* first; T* last; T* end;
    T* GetAt(unsigned int index);
    T* At(unsigned int index);
    static T s_default;
    __forceinline unsigned int sizeInline() const { return first == 0 ? 0 : last - first; }
    __forceinline T& checked(unsigned i) { if (!(i < sizeInline())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) {
        if (first == 0 || i >= sizeInline()) return s_default;
        return checked(i);
    }
};
}
namespace std {
template<> class vector<unsigned int> {
public:
    int unk0; unsigned int* first; unsigned int* last; unsigned int* end;
    unsigned int size();
};
}
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class Lookup = NoMemberLookup, class Storage = InternalStorage, class Notification = ObserverNotification>
class Attribute : public IAttribute {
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
    int unk4, unk8;
    T value;
    T* GetAddress_0xC();
    T Get();
    virtual void SetValue(T v);
};
}
class PartyTacticEntry {
public:
    int pad0[0x58/4];
    SmartData::Attribute<bool> enabled;
    void Reset();
};
class TutorialControl {
public:
    void SendEvent(int type, CScriptEvent* ev);
};
class CCModule {
public:
    int pad0[0x498/4];
    TutorialControl* tutorial;
};
class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;
class PartyTactics {
public:
    int pad0[0x58/4];
    unsigned int ownerId;
    SmartData::Attribute<bool> enabled;
    SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*> > tacticsList;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> > > presetIdList;
    ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry*> > customPresets;
    SmartData::Attribute<int> numCustomSlots, presetIndex, presetType;
    SmartData::Attribute<bool> dirty;
    static void CopyEntryValues(ECBase::ECDynArray<PartyTacticEntry*>* dst, ECBase::ECDynArray<PartyTacticEntry*>* src);
    void SetPresetId(int presetId);
    bool HandleMessage_LoadPresetMessage(void* message);
};

__forceinline void SetEntryFlag(PartyTacticEntry* entry, unsigned offset, bool value) {
    SmartData::Attribute<bool>* flag = reinterpret_cast<SmartData::Attribute<bool>*>(reinterpret_cast<char*>(entry) + offset);
    flag->SetValue(value);
}

// FUNCTION: 0x007AE4B0
bool PartyTactics::HandleMessage_LoadPresetMessage(void* message)
{
    int* msg = (int*)message;
    SmartData::Attribute<bool>* volatile dirtyPtr = &dirty;
    *(bool*)dirty.GetAddress_0xC() = false;
    if (msg[2] == 2) {
        *(bool*)enabled.GetAddress_0xC() = true;
        enabled.NotifyObservers();
        int index = msg[1];
        if (index >= 0) {
            ECBase::ECDynArray<SmartData::Attribute<int> >* ids =
                (ECBase::ECDynArray<SmartData::Attribute<int> >*)presetIdList.GetAddress_0xC();
            int count = ids->sizeInline();
            if (index < count) {
                SmartData::Attribute<int>* a = ids->GetAt(index);
                int presetId = a->Get();
                if (presetId != 0) {
                    SetPresetId(presetId);
                    if (g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->tutorial != 0) {
                        CCModule* m = g_clientExoApp->GetModule();
                        m->tutorial->SendEvent(0x430, 0);
                    }
                }
            }
        }
    } else if (msg[2] == 1) {
        *(bool*)enabled.GetAddress_0xC() = true;
        enabled.NotifyObservers();
        int index = msg[1];
        if (index >= 0) {
            int count = customPresets.sizeInline();
            if (index < count) {
                ECBase::ECDynArray<PartyTacticEntry*>* src = customPresets.At(index);
                CopyEntryValues(tacticsList.GetAddress_0xC(), src);
                *(int*)presetIndex.GetAddress_0xC() = msg[1];
                *(int*)presetType.GetAddress_0xC() = 1;
                presetType.NotifyObservers();
                presetIndex.NotifyObservers();
                tacticsList.NotifyObservers();
                if (g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->tutorial != 0) {
                    CCModule* m = g_clientExoApp->GetModule();
                    m->tutorial->SendEvent(0x430, 0);
                }
            }
        }
    } else {
        *(bool*)enabled.GetAddress_0xC() = false;
        enabled.NotifyObservers();
        *(int*)presetIndex.GetAddress_0xC() = 0;
        *(int*)presetType.GetAddress_0xC() = 0;
        presetType.NotifyObservers();
        presetIndex.NotifyObservers();
        ECBase::ECDynArray<PartyTacticEntry*>* list = tacticsList.GetAddress_0xC();
        for (unsigned int i = 0; i < ((std::vector<unsigned int>*)list)->size(); ++i) {
            (*list)[i]->Reset();
            SetEntryFlag((*list)[i], offsetof(PartyTacticEntry, enabled), false);
        }
        tacticsList.NotifyObservers();
    }
    dirtyPtr->NotifyObservers();
    return true;
}
// end
