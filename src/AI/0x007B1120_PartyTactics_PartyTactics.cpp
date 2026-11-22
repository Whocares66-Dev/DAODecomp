// Candidate for 0x007B1120 PartyTactics::PartyTactics.

#include "Messages/IObservable.h"  // verified class header (tools/adopt.py)
namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad0;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace Messages {

class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* arg);
    void* observers;
};
}

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    wchar_t* c_str() { wchar_t* p = *(wchar_t**)buf; if (cap < 8) p = buf; return p; }
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    unsigned size;
    unsigned cap;
};

template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int newSize);
    int pad[4];
};
}

class PartyTacticEntry;

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    void _Tidy();
    ~ECDynArray() { _Tidy(); }
    int pad[4];
};
// Pointer arrays share the void-pointer vector storage and cleanup.
template<class T> class ECDynArray<T*> : public std::vector<void*> {
public:
    ECDynArray(unsigned int count);
};
template<class K, class V, class P> class ECHashMap;
template<class K> class ECHashParams;
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

class DirtyPresetMessage;
class LoadPresetMessage;
class SavePresetMessage;
class SetBehaviourMessage;
class RefreshTacticsDataMessage;
class ValidateActionMessage;

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class IndexedMemberLookup;
template<class T> class IndexedPointerMemberLookup;
class NamedMemberLookup;

class IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~IAttribute();
    virtual int HasMember(unsigned int key);
};


template<class A, class B, class C, class D> class Attribute {
public:
    Attribute();
    Attribute(const A& value);
    A Get();
    A value;
    int pad[3];
    ~Attribute();
};

template<> Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification>::Attribute(const bool& value) throw();
template<> Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification>::Attribute(const int& value) throw();

template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    int pad[8];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> SmartNamedAttribute;

class PartyTactics : public SmartData::SmartObject {
public:
    PartyTactics(unsigned int ownerId);
    int pad0[(0x58 - sizeof(SmartData::SmartObject)) / 4];
    unsigned int ownerId;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enabled;
    SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>, SmartData::IndexedPointerMemberLookup<PartyTacticEntry>, SmartData::InternalStorage, SmartData::ObserverNotification> tacticsList;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> presetIdList;
    std::vector<ECBase::ECDynArray<PartyTacticEntry*>> customPresets;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> numCustomSlots;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> presetIndex;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> presetType;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> dirty;

    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PartyTactics();
    void SetNumTactics(unsigned int n);
};

// FUNCTION: 0x007B1120
PartyTactics::PartyTactics(unsigned int ownerId)
    : ownerId(ownerId),
      enabled((*(bool*)&ownerId = true, *(bool*)&ownerId)),
      tacticsList(ECBase::ECDynArray<PartyTacticEntry*>(0)),
      presetIdList(ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >(0)),
      customPresets(0),
      numCustomSlots((*(int*)&ownerId = 3, *(int*)&ownerId)),
      presetIndex((*(int*)&ownerId = 0, *(int*)&ownerId)),
      presetType((*(int*)&ownerId = 1, *(int*)&ownerId)),
      dirty((*(bool*)&ownerId = false, *(bool*)&ownerId))
{
    { std::wstring name(L"DirtyPresetMessage"); MessageFactoryRegistry::Get()->RegisterText<DirtyPresetMessage>(name); }
    { std::wstring name(L"LoadPresetMessage"); MessageFactoryRegistry::Get()->RegisterText<LoadPresetMessage>(name); }
    { std::wstring name(L"SavePresetMessage"); MessageFactoryRegistry::Get()->RegisterText<SavePresetMessage>(name); }
    { std::wstring name(L"SetBehaviourMessage"); MessageFactoryRegistry::Get()->RegisterText<SetBehaviourMessage>(name); }
    { std::wstring name(L"RefreshTacticsDataMessage"); MessageFactoryRegistry::Get()->RegisterText<RefreshTacticsDataMessage>(name); }
    { std::wstring name(L"ValidateActionMessage"); MessageFactoryRegistry::Get()->RegisterText<ValidateActionMessage>(name); }
    { std::wstring name(L"Enabled"); ownerId = Crc32Wide(name.c_str(), name.size); SmartNamedAttribute* a = this; a->AddMember(ownerId, &enabled); a->SetMemberName(&name, ownerId); }
    { std::wstring name(L"TacticsList"); unsigned int key = Crc32Wide(name.c_str(), name.size); SmartNamedAttribute* a = this; a->AddMember(key, &tacticsList); a->SetMemberName(&name, key); }
    { std::wstring name(L"PresetIdList"); unsigned int key = Crc32Wide(name.c_str(), name.size); SmartNamedAttribute* a = this; a->AddMember(key, &presetIdList); a->SetMemberName(&name, key); }
    { std::wstring name(L"NumCustomSlots"); unsigned int key = Crc32Wide(name.c_str(), name.size); SmartNamedAttribute* a = this; a->AddMember(key, &numCustomSlots); a->SetMemberName(&name, key); }
    { std::wstring name(L"PresetIndex"); unsigned int key = Crc32Wide(name.c_str(), name.size); SmartNamedAttribute* a = this; a->AddMember(key, &presetIndex); a->SetMemberName(&name, key); }
    { std::wstring name(L"PresetType"); unsigned int key = Crc32Wide(name.c_str(), name.size); SmartNamedAttribute* a = this; a->AddMember(key, &presetType); a->SetMemberName(&name, key); }
    { std::wstring name(L"Dirty"); unsigned int key = Crc32Wide(name.c_str(), name.size); SmartNamedAttribute* a = this; a->AddMember(key, &dirty); a->SetMemberName(&name, key); }
    customPresets.resize(numCustomSlots.Get());
    SetNumTactics(4);
}
