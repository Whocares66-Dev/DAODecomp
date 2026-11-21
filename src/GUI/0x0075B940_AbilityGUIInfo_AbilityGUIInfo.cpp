// Candidate for 0x0075B940 AbilityGUIInfo::AbilityGUIInfo. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0;
    wchar_t* ptr;
    int pad1[3];
    unsigned size;
    unsigned capacity;
    __forceinline const wchar_t* c_str() const { const wchar_t* p; if(capacity >= 8) p=ptr; else p=(const wchar_t*)&ptr; return p; }

};
}

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
struct NoMemberLookup {};
struct PointerMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class Lookup, class Storage, class Notify>
class Attribute {
public:
    Attribute() {}
    Attribute(const T& init) throw();
    ~Attribute();
    int pad[4];
};
}

namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams {};
}

class AbilityInstance;
class Ability;

namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
};

}
namespace Messages {
class Observable {
public:
    virtual ~Observable();
    int pad[3];
};
}
namespace SmartData {

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    Attribute() {}
    Attribute(int* init);
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    ~Attribute();
    int pad[3];
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    void* observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class AbilityGUIInfo : public SmartData::SmartObject {
public:
    AbilityGUIInfo();
    virtual ~AbilityGUIInfo();
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    SmartData::Attribute<Ability*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr78;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr88;
    SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr98;
};

// FUNCTION: 0x0075B940
AbilityGUIInfo::AbilityGUIInfo()
    : attr58((Ability*)0), attr68(0), attr78(0), attr88(0), attr98((AbilityInstance*)0)
{
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* named = this;
    {
        std::wstring name(L"AbilityTemplate");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size);
        named->AddMember(key, &attr58);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Row");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size);
        named->AddMember(key, &attr68);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Column");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size);
        named->AddMember(key, &attr78);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"DisplayState");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size);
        named->AddMember(key, &attr88);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"AbilityInstance");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size);
        named->AddMember(key, &attr98);
        named->SetMemberName(&name, key);
    }
}
