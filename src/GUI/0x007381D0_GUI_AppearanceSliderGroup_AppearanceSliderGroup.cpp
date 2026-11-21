namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int allocPad;
    wchar_t* ptr;
    int bufPad[3];
    unsigned int size;
    unsigned int capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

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
    char observed[0x10];
};

class Observable { public: virtual ~Observable(); };
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual void HasMember(); };
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct TlkString {};

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const T& value) throw();
    virtual ~Attribute();
    virtual void Slot1();
    virtual void Slot2();
    virtual void AddMember(unsigned int key, void* value);
    virtual void Slot4();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};

template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void*, unsigned int);
};
namespace MessagesDummy {}

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
    char pad0[0x58 - 0x24];
};
}

namespace GUI {
class AppearanceSliderGroup : public SmartData::SmartObject {
public:
    AppearanceSliderGroup(void* name);
    virtual ~AppearanceSliderGroup();
    SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    char pad1[0x30];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr8c;
};
}

// FUNCTION: 0x007381D0
GUI::AppearanceSliderGroup::AppearanceSliderGroup(void* name)
    : attr58(*(SmartData::TlkString*)name), attr8c(true)
{
    typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttr;
    unsigned int key;
    SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* base = this;
    {
        std::wstring s(L"Name");
        wchar_t* data;
        if (s.capacity >= 8) data = s.ptr;
        else data = (wchar_t*)&s.ptr;
        key = Crc32Wide(data, s.size);
        base->AddMember(key, &attr58);
        base->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Enabled");
        wchar_t* data;
        if (s.capacity >= 8) data = s.ptr;
        else data = (wchar_t*)&s.ptr;
        key = Crc32Wide(data, s.size);
        base->AddMember(key, &attr8c);
        base->SetMemberName(&s, key);
    }
}
