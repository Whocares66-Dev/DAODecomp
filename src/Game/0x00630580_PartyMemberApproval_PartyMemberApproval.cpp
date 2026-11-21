

namespace std {
struct wstring {
    int reserved;
    union { int buf[4]; wchar_t* ptr; } storage;
    unsigned int size;
    unsigned int capacity;
    wstring(const wchar_t* s);
    ~wstring();
    const wchar_t* c_str() const { const wchar_t* p = storage.ptr; if (capacity < 8) p = (const wchar_t*)storage.buf; return p; }
};
}

unsigned int Crc32Wide(const wchar_t* data, int length);

class LocString {
public:
    LocString();
    int pad0[2];
    std::wstring text;
    int unk24;
};

namespace Messages { class Observable { public: virtual void Slot0(); virtual void AddObserver(); int pad[13]; }; }
namespace SmartData {
class IAttribute;
struct TlkString { int pad[13]; };
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
}
namespace ECBase {
template<class K> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}

namespace SmartData {
template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const T& v) throw();
    Attribute(const T* v);
    Attribute(const LocString& v);
    ~Attribute();
    int pad[4];
};

class IAttribute {
public:
    virtual void FindMember();
    virtual void Slot1();
    virtual void HasMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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
    virtual void* Clone();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ObjectIdAttr;
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ApprovalAttr;
typedef SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> DescAttr;
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> MapAttr;

class PartyMemberApproval : public SmartData::SmartObject {
public:
    PartyMemberApproval();
    virtual ~PartyMemberApproval();
    ObjectIdAttr objectId;
    ApprovalAttr approval;
    DescAttr desc;
};

// FUNCTION: 0x00630580
PartyMemberApproval::PartyMemberApproval() : objectId(0u), approval(0), desc(LocString()) {
    unsigned int h;
    {
        std::wstring n(L"ObjectID");
        h = Crc32Wide(n.c_str(), n.size);
        static_cast<MapAttr*>(this)->AddMember(h, &objectId);
        static_cast<MapAttr*>(this)->SetMemberName(&n, h);
    }
    {
        std::wstring n(L"Approval");
        h = Crc32Wide(n.c_str(), n.size);
        static_cast<MapAttr*>(this)->AddMember(h, &approval);
        static_cast<MapAttr*>(this)->SetMemberName(&n, h);
    }
    {
        std::wstring n(L"Desc");
        h = Crc32Wide(n.c_str(), n.size);
        static_cast<MapAttr*>(this)->AddMember(h, &desc);
        static_cast<MapAttr*>(this)->SetMemberName(&n, h);
    }
}






