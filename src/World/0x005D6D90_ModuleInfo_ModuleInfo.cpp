// Candidate for 0x005D6D90 ModuleInfo::ModuleInfo. Check: python tools/daocheck.py <this file>

namespace ECBase {
struct ECString { int pad[2]; };
template<class K> struct ECHashParams { int pad; };
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
}

namespace std {
class wstring {
public:
    int unk0;
    wchar_t* ptr;
    int unk8[3];
    unsigned size;
    unsigned capacity;
    wstring(const wchar_t* s);
    ~wstring();
};
}



namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
class ObserverNotification { public: virtual ~ObserverNotification(); };
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual void HasMember(); };

template<class T, class L, class S, class N>
class Attribute {
public:
    int pad[10];
    Attribute(void* value);
    ~Attribute();
};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    int pad[13];
};
}

namespace Messages {
class MessageReceiver {
public:
    MessageReceiver();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    Observer();
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    MessageObserver();
    virtual void* Clone();
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class ModuleInfo : public SmartData::SmartObject {
public:
    ModuleInfo(void* name, void* displayName, void* description);
    virtual ~ModuleInfo();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr80;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrA8;
};

unsigned int Crc32Wide(void* data, int length);

// FUNCTION: 0x005D6D90
ModuleInfo::ModuleInfo(void* name, void* displayName, void* description)
    : attr58(name), attr80(displayName), attrA8(description)
{
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* map = this;

    {
        std::wstring s(L"Name");
        unsigned int key = Crc32Wide(s.capacity >= 8 ? s.ptr : (void*)&s.ptr, s.size);
        map->AddMember(key, &attr58);
        map->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"DisplayName");
        unsigned int key = Crc32Wide(s.capacity >= 8 ? s.ptr : (void*)&s.ptr, s.size);
        map->AddMember(key, &attr80);
        map->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Description");
        unsigned int key = Crc32Wide(s.capacity >= 8 ? s.ptr : (void*)&s.ptr, s.size);
        map->AddMember(key, &attrA8);
        map->SetMemberName(&s, key);
    }
}

