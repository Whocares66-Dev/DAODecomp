#include <intrin.h>
#pragma intrinsic(_ReadBarrier)

#include "SmartData/IAttribute.h"

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification> class Attribute : public IAttribute {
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
    int Get();
    __declspec(noinline) T* GetAddress_0xC() { return &val; }
    int pad[2];
    T val;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline unsigned int size() const {
        return this->_Myfirst == 0 ? 0 : (unsigned int)(this->_Mylast - this->_Myfirst);
    }
    __forceinline T& operator[](unsigned int i) {
        T* begin = this->_Myfirst;
        _ReadBarrier();
        // Preserve the backing pointer while reading the current extent.
        if (i < (begin ? (unsigned)(this->_Mylast - begin) : 0))
            return begin[i];
        return s_default;
    }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return this->_Myfirst[n];
    }
    static T s_default;
};
}

class PartyTacticEntry;

namespace std {
template<> vector<PartyTacticEntry*>::size_type vector<PartyTacticEntry*>::size() const;
}

class PartyTacticEntry {
public:
    void Reset();
};

namespace ECBase {
template<> __forceinline PartyTacticEntry*& ECDynArray<PartyTacticEntry*>::operator[](unsigned int i) {
    if (i < size()) return ElementAt(i);
    return s_default;
}
}

class CScriptEvent;

class AIMaster {
public:
    void DeliverNow(unsigned int sender, unsigned int recipient, int eventType, CScriptEvent* event);
};

struct CClientExoApp {
    char pad0[0x1ac];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;

class CDataArrays {
public:
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
    void SetObject(unsigned int index, unsigned int value);
    void SetInteger(unsigned int index, int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned int creator;
    char pad28[0x50 - 0x28];
};

class PartyTactics {
public:
    char pad0[0x58];
    unsigned int ownerId;
    char pad1[0x6c - 0x5c];
    SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*> > tacticsList;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> > > presetIdList;
    char pad2[0xc4 - 0xa4];
    SmartData::Attribute<int> presetIndex;
    SmartData::Attribute<int> presetType;
    void SetPresetId(int presetId);
};

// FUNCTION: 0x007ADB40
void PartyTactics::SetPresetId(int presetId)
{
    int presetIndexFound = 0;
    ECBase::ECDynArray<SmartData::Attribute<int> >* ids =
        presetIdList.GetAddress_0xC();
    for (;;) {
        if ((unsigned int)presetIndexFound >= ids->size()) {
            presetIndexFound = -1;
            break;
        }
        if ((*ids)[presetIndexFound].Get() == presetId) {
            break;
        }
        ++presetIndexFound;
    }
    if (presetIndexFound < 0) {
        return;
    }

    ECBase::ECDynArray<PartyTacticEntry*>* entries =
        tacticsList.GetAddress_0xC();
    for (unsigned int j = 0; j < entries->std::vector<PartyTacticEntry*>::size(); ++j) {
        (*entries)[j]->Reset();
    }

    CScriptEvent* ev = new CScriptEvent();
    ev->creator = ownerId;
    ev->SetObject(0, ownerId);
    ev->SetInteger(0, presetId);
    ev->type = 0x53;
    g_clientExoApp->aiMaster->DeliverNow(ownerId, ownerId, 10, ev);

    *presetIndex.GetAddress_0xC() = presetIndexFound;
    *presetType.GetAddress_0xC() = 2;
    presetType.NotifyObservers();
    presetIndex.NotifyObservers();
    tacticsList.NotifyObservers();
}
