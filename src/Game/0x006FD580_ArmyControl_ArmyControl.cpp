namespace std {
template<class T>
class vector {
public:
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[4];
};

class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    wchar_t* storage;
    int unk8[3];
    unsigned int size;
    unsigned int capacity;
};
}

class ArmyInfo {
public:
    ArmyInfo(int armyId, int actionSet);
    char pad[0xe8];
};

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
template<class T>
class ECDynArray {
public:
    int pad[4];
};
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct IndexedPointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const T& value) throw();
    ~Attribute() throw();
    int pad[4];
};

template<class T>
class Attribute<ECBase::ECDynArray<T>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::vector<void*>& other);
    ~Attribute() throw();
    int pad[7];
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    char pad0[4];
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
    virtual void OnNotify(void* message);
};

class ObservableBase {
public:
    virtual ~ObservableBase();
};
}

namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember();
    virtual ~IAttribute();
    virtual bool HasMember();
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> NamedAttributes;

class SmartObject : public Messages::MessageObserver, public NamedAttributes, public Messages::ObservableBase {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad0[0x58 - 0x24];
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
    char pad0[4];
    NamedAttributes inner4;
};
}

class ArmyControl : public SmartData::SmartObject {
public:
    ArmyControl();
    virtual void * GetClassInfo();
    virtual void * Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ArmyControl();
    std::vector<void*> armyInfos;
    SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> armies;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> actionSet;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enabled;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> newActionSet;
    ArmyInfo* defaultArmyInfo;
};

unsigned int Crc32Wide(void* data, int length);

static __forceinline unsigned int HashName(std::wstring& s)
{
    wchar_t* p = s.storage;
    if (s.capacity < 8) {
        p = (wchar_t*)&s.storage;
    }
    return Crc32Wide(p, s.size);
}

// FUNCTION: 0x006FD580
ArmyControl::ArmyControl()
    : SmartData::SmartObject(),
      armyInfos(0),
      armies(std::vector<void*>()),
      actionSet(0),
      enabled(true),
      newActionSet(false)
{
    unsigned int key;
    defaultArmyInfo = 0;
    {
        std::wstring s(L"Armies");
        SmartData::NamedAttributes* na = (SmartData::NamedAttributes*)((char*)this + 0x1c);
        key = HashName(s);
        na->AddMember(key, &armies);
        na->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Enabled");
        SmartData::NamedAttributes* na = (SmartData::NamedAttributes*)((char*)this + 0x1c);
        key = HashName(s);
        na->AddMember(key, &enabled);
        na->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"ActionSet");
        SmartData::NamedAttributes* na = (SmartData::NamedAttributes*)((char*)this + 0x1c);
        key = HashName(s);
        na->AddMember(key, &actionSet);
        na->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"NewActionSet");
        SmartData::NamedAttributes* na = (SmartData::NamedAttributes*)((char*)this + 0x1c);
        key = HashName(s);
        na->AddMember(key, &newActionSet);
        na->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"ArmyControl");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        key = HashName(s);
        tm->SetObject(key, this);
        tm->inner4.SetMemberName(&s, key);
    }
    defaultArmyInfo = new ArmyInfo(0, 0);
}

