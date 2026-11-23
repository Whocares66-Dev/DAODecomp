#define wstring ObserverSDKWString
#include <vector>
#undef wstring
// IAttribute is declared locally because its shared header imports xstring,
// which conflicts with the required std::wstring stand-in. The inherited
// HasMember and GetMemberId implementations follow the matched SmartObject ctor.
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual unsigned char SetMemberName(void* name, unsigned int key) = 0;
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key) = 0;
    virtual void vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(void* text) = 0;
    virtual void* GetTextInto(void* outText) = 0;
    virtual void* GetText(void* out) = 0;
    virtual double GetNumber() = 0;
    virtual int* GetTypeTag() = 0;
    virtual bool SetFromAttribute(void* other) = 0;
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();


};
}



#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
namespace Messages {
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad0;
    union {
        int raw[4];
        wchar_t* ptr;
    } storage;
    unsigned size;
    unsigned capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[12]; };
template<class K> struct ECHashParams { };
class ECString {
public:
    int pad[7];
};
}

namespace SmartData {
struct NamedMemberLookup { };
struct NoMemberLookup { };
struct InternalStorage { };
class ObserverNotification { public: virtual ~ObserverNotification(); int observers; };
template<class T> class Storage { public: T value; };

template<class A, class B, class C, class D>
class Attribute : public IAttribute, public Storage<A>, public ObserverNotification {
public:
    Attribute(const A& v) throw();
    ~Attribute();
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    virtual void Set(A v);

};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Storage<ECBase::ECString>, public ObserverNotification {
public:
    Attribute(const std::wstring& v);
    ~Attribute();
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    virtual void Set(const std::wstring& v);

};

template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    ~Attribute();
    virtual void* FindMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*,unsigned int);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual void* CreateMemberIterator();
    virtual void Set(const ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >&);
    ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> > value;
};

typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;

class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();

};
}

class PartyTacticEntry : public SmartData::SmartObject {
public:
    PartyTacticEntry();
    virtual ~PartyTacticEntry();
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enabled;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> target;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> targetId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> condition;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> conditionId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> command;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> commandParam;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> commandItem;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> itemName;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> itemIcon;
    std::wstring itemTag;
    std::wstring itemResRef;
};

// FUNCTION: 0x007AD310
PartyTacticEntry::PartyTacticEntry()
    : SmartData::SmartObject(),
      enabled(false),
      target(0),
      targetId(0u),
      condition(0),
      conditionId(0u),
      command(0),
      commandParam(0),
      commandItem(0xffffffffu),
      itemName(std::wstring()),
      itemIcon(std::wstring())
{
    // Attribute calls through the attribute base's vtable (not devirtualized inside the constructor).
    SmartData::IAttribute* attr = static_cast<SmartData::IAttribute*>(static_cast<SmartData::SmartAttribute*>(this));
    {
        std::wstring name(L"Enabled");
        unsigned id = Crc32Wide(name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage, name.size);
        attr->AddMember(id, &enabled);
        attr->SetMemberName(&name, id);
    }
    {
        std::wstring name(L"Target");
        unsigned id = Crc32Wide(name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage, name.size);
        attr->AddMember(id, &target);
        attr->SetMemberName(&name, id);
    }
    {
        std::wstring name(L"TargetID");
        unsigned id = Crc32Wide(name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage, name.size);
        attr->AddMember(id, &targetId);
        attr->SetMemberName(&name, id);
    }
    {
        std::wstring name(L"Condition");
        unsigned id = Crc32Wide(name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage, name.size);
        attr->AddMember(id, &condition);
        attr->SetMemberName(&name, id);
    }
    {
        std::wstring name(L"ConditionID");
        unsigned id = Crc32Wide(name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage, name.size);
        attr->AddMember(id, &conditionId);
        attr->SetMemberName(&name, id);
    }
    {
        std::wstring name(L"Command");
        unsigned id = Crc32Wide(name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage, name.size);
        attr->AddMember(id, &command);
        attr->SetMemberName(&name, id);
    }
    {
        std::wstring name(L"CommandParam");
        unsigned id = Crc32Wide(name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage, name.size);
        attr->AddMember(id, &commandParam);
        attr->SetMemberName(&name, id);
    }
    {
        std::wstring name(L"CommandItem");
        unsigned id = Crc32Wide(name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage, name.size);
        attr->AddMember(id, &commandItem);
        attr->SetMemberName(&name, id);
    }
    {
        std::wstring name(L"ItemName");
        unsigned id = Crc32Wide(name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage, name.size);
        attr->AddMember(id, &itemName);
        attr->SetMemberName(&name, id);
    }
    {
        std::wstring name(L"ItemIcon");
        unsigned id = Crc32Wide(name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage, name.size);
        attr->AddMember(id, &itemIcon);
        attr->SetMemberName(&name, id);
    }
    enabled.Set(true);
}

