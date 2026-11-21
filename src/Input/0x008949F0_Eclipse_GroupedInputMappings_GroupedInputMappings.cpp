struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace std {
template <class T> struct vector {
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
struct wstring {
    wstring(const wchar_t* s);
    wstring(const wstring& source);
    ~wstring();
    int pad[7];
};
}

namespace stdext {
template <class K, class V> struct hash_map {
    void clear();
};
}

namespace ECBase {
template <class K, class V, class P> struct ECHashMap;
template <class T> struct ECHashParams;
struct ECString;
template <class T> struct ECDynArray {
    void DeleteAll(bool freeStorage);
};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    std::vector<void*> observed;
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
class IAttribute {
public:
    virtual void FindMember();
    virtual void vf04();
    virtual void HasMember();
    virtual void AddMember();
    virtual void RemoveMember(unsigned int key);
    virtual void SetMemberName();
    virtual unsigned int GetMemberId(void* name);
};
class AttrB {
public:
    virtual void GetOwnerB();
};

struct NamedMemberLookup;
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template <class A, class B, class C, class D> struct Attribute {
    Attribute(void* src);
    ~Attribute();
    int pad[10];
};
template <> struct Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public AttrB {
public:
    Attribute(void* src);
    ~Attribute();
    virtual void FindMember();
    virtual void AddMember() {}
    virtual void RemoveMember(unsigned int key) {}
    virtual void SetMemberName() {}
    int pad[13];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject(void* unused);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};

class TokenData {
public:
    virtual void FindMember();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual unsigned int GetHash(void* name);
};
class TokenManager {
public:
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    int unk0;
    TokenData tokenData;
};
}

namespace Eclipse {
class GroupedInputMappings : public SmartData::SmartObject {
public:
    GroupedInputMappings(const GroupedInputMappings& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GroupedInputMappings();
    static ClassInfo s_classInfo;
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrMap;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrString;
    std::wstring name;
    std::vector<void*> ids;
};
}

// FUNCTION: 0x008949F0
Eclipse::GroupedInputMappings::~GroupedInputMappings()
{
    SmartData::IAttribute* a = this;
    {
        std::wstring s1(L"RemappingError");
        a->RemoveMember(a->GetMemberId(&s1));
    }
    {
        std::wstring s2(L"Mappings");
        a->RemoveMember(a->GetMemberId(&s2));
    }
    {
        std::wstring s3(L"InputMappings");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        tm->ClearObject(tm->tokenData.GetHash(&s3));
    }
    ((stdext::hash_map<int, int>*)((Stub*)&attrMap)->GetAddress_0xC())->clear();
    ((ECBase::ECDynArray<void*>*)&ids)->DeleteAll(false);
}

