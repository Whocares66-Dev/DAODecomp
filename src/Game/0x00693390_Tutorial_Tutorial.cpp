namespace std {
struct wstring {
    int allocator;
    union { wchar_t* ptr; int buf[4]; } storage;
    unsigned size;
    unsigned capacity;
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase { struct ECString { int v; }; template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
struct TlkString { int v; };

namespace Messages {
class MessageReceiver {
public:
    int pad;
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
};
class Observer {
public:
    void* observed[4];
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void*);
};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};

struct NamedMemberLookup {};

class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
namespace detail {}
class ObserverNotification { public: virtual ~ObserverNotification(); };
template<class T, class L, class S, class N>
class Attribute {
public:
    int data[13];
    Attribute(void* v);
    ~Attribute();
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    int pad[13];
    virtual void FindMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> NamedAttribute;

class SmartObject : public Messages::MessageObserver, public NamedAttribute {
public:
    SmartObject();
    virtual ~SmartObject();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
};
}

unsigned int Crc32Wide(void* data, int length);

class Tutorial : public SmartData::SmartObject {
public:
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr8c;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrC0;
public:
    Tutorial(void* title, void* text, void* codexResRef);
    virtual ~Tutorial();
};

// FUNCTION: 0x00693390
Tutorial::Tutorial(void* title, void* text, void* codexResRef)
    : attr58(title), attr8c(text), attrC0(codexResRef)
{
    {
        std::wstring s(L"Title");
        unsigned int h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size);
        SmartData::NamedAttribute* ia = this;
        ia->AddMember(h, &attr58);
        ia->SetMemberName(&s, h);
    }
    {
        std::wstring s(L"Text");
        unsigned int h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size);
        SmartData::NamedAttribute* ia = this;
        ia->AddMember(h, &attr8c);
        ia->SetMemberName(&s, h);
    }
    {
        std::wstring s(L"CodexResRef");
        unsigned int h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size);
        SmartData::NamedAttribute* ia = this;
        ia->AddMember(h, &attrC0);
        ia->SetMemberName(&s, h);
    }
}


