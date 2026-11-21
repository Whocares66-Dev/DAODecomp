// Candidate for 0x006A96C0 CCreatureAttribute::CCreatureAttribute.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    __forceinline const wchar_t* data() const { return cap >= 8 ? ptr : (const wchar_t*)&ptr; }
    int pad0;
    const wchar_t* ptr;
    int pad1[3];
    int len;
    unsigned int cap;
};
}

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification { virtual ~ObserverNotification(); int pad[13]; };

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const T& value) throw();
    ~Attribute() throw();
    int pad[4];
};

class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void GetMemberId();
    virtual void GetMemberName();
};
}
namespace ECBase { template<class K> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual ~Attribute();
    virtual void GetMemberName();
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
    int unk4;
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
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class CCreatureAttribute : public SmartData::SmartObject {
public:
    CCreatureAttribute();
    virtual ~CCreatureAttribute();
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> base;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> current;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> total;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> modifier;
};

// FUNCTION: 0x006A96C0
CCreatureAttribute::CCreatureAttribute()
    : base(0.0f), current(0.0f), total(0.0f), modifier(0.0f)
{
    SmartData::IAttribute* h = this;
    {
        std::wstring name(L"Base");
        unsigned int key = Crc32Wide((void*)name.data(), name.len);
        h->AddMember(key, &base);
        h->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Current");
        unsigned int key = Crc32Wide((void*)name.data(), name.len);
        h->AddMember(key, &current);
        h->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Total");
        unsigned int key = Crc32Wide((void*)name.data(), name.len);
        h->AddMember(key, &total);
        h->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Modifier");
        unsigned int key = Crc32Wide((void*)name.data(), name.len);
        h->AddMember(key, &modifier);
        h->SetMemberName(&name, key);
    }
}
