// Candidate for 0x006ED1C0 ConversationLine::ConversationLine.

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class Observable { public: virtual ~Observable(); int observers; };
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
    int observedBegin;
    int observedEnd;
    int observedCap;
    int observedSize;
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace std {
class wstring {
public:
    int header;
    union { int storage[4]; wchar_t* ptr; };
    __forceinline void* data() const { return capacity >= 8 ? ptr : (void*)storage; }
    unsigned int size;
    unsigned int capacity;
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
class ObserverNotification : public Messages::Observable { public: virtual ~ObserverNotification(); };

struct NamedMemberLookup {};
class IAttribute {
public:
    virtual void* FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
}
namespace ECBase {
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}
namespace SmartData {
template <class T, class A, class B, class C> class Attribute;
template <> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void* FindMember();
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrBaseA;

template <class T, class A, class B, class C>
class Attribute {
public:
    int pad[4];
    Attribute(const T& value) throw();
    ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public AttrBaseA {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void* GetOwner();
    virtual ~SmartObject();
};
}


typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrU;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrB;

__forceinline const bool& MakeTrueRef(unsigned int& v)
{
    *(bool*)&v = true;
    return *(bool*)&v;
}

class ConversationLine : public SmartData::SmartObject {
public:
    ConversationLine(unsigned int line_strref);
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    AttrU attr58;
    AttrU attr68;
    AttrB attr78;
    virtual ~ConversationLine();
};

// FUNCTION: 0x006ED1C0
ConversationLine::ConversationLine(unsigned int line_strref)
    : SmartData::SmartObject(), attr58(0u), attr68(line_strref), attr78(MakeTrueRef(line_strref))
{
    SmartData::AttrBaseA* ab = this;
    {
        std::wstring name(L"Speaker");
        void* p = name.data();
        unsigned int key = Crc32Wide(p, name.size);
        ab->AddMember(key, &attr58);
        ab->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Line");
        void* p = name.data();
        unsigned int key = Crc32Wide(p, name.size);
        ab->AddMember(key, &attr68);
        ab->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Player");
        void* p = name.data();
        unsigned int key = Crc32Wide(p, name.size);
        ab->AddMember(key, &attr78);
        ab->SetMemberName(&name, key);
    }
}

