// Candidate for 0x006ECFE0 ConversationLine::ConversationLine. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int alloc;
    union { wchar_t* ptr; int buf[4]; };
    unsigned int size;
    unsigned int capacity;
    wstring(const wchar_t* s);
    ~wstring();
    __forceinline void* data() const { return capacity >= 8 ? ptr : (void*)buf; }
};
}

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

class ConversationLine : public SmartData::SmartObject {
public:
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr78;
    ConversationLine(unsigned int speaker_name_strref, unsigned int line_strref);
    virtual ~ConversationLine();
};

// FUNCTION: 0x006ECFE0
ConversationLine::ConversationLine(unsigned int speaker_name_strref, unsigned int line_strref)
    : attr58(speaker_name_strref), attr68(line_strref), attr78(*(bool*)&speaker_name_strref = false)
{
    {
        std::wstring name(L"Speaker");
        void* p = name.data();
        unsigned int key = Crc32Wide(p, name.size);
        SmartData::AttrBaseA* ab = this;
        ab->AddMember(key, &attr58);
        ab->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Line");
        void* p = name.data();
        unsigned int key = Crc32Wide(p, name.size);
        SmartData::AttrBaseA* ab = this;
        ab->AddMember(key, &attr68);
        ab->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Player");
        void* p = name.data();
        unsigned int key = Crc32Wide(p, name.size);
        SmartData::AttrBaseA* ab = this;
        ab->AddMember(key, &attr78);
        ab->SetMemberName(&name, key);
    }
}

