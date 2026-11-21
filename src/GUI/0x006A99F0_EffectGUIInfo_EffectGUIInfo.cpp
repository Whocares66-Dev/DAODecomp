namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    };
    unsigned size;
    unsigned capacity;
    __forceinline wchar_t* MyPtr() { wchar_t* p = ptr; if (capacity < 8) p = buf; return p; }
};
}

unsigned int __cdecl Crc32Wide(void* data, int length);

namespace ECBase {
template<class K, class V, class P> struct ECHashMap {};
template<class K> struct ECHashParams {};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct NamedMemberLookup {};

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const T& value) throw();
    ~Attribute();
    int unk[4];
};

class IAttribute {
public:
    virtual void* FindMember();
    virtual void Slot1();
    virtual void HasMember();
};

typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > HashMapT;

template<>
class Attribute<HashMapT, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
typedef Attribute<HashMapT, NamedMemberLookup, InternalStorage, ObserverNotification> HashAttrA;

class HashAttrB {
public:
    virtual ~HashAttrB();
    int unk4;
};

class HashAttr : public HashAttrA, public HashAttrB {
public:
    ~HashAttr();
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
class SmartObject : public Messages::MessageObserver, public HashAttr {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    
    int pad[12];
};
}

class EffectGUIInfo : public SmartData::SmartObject {
public:
    EffectGUIInfo();
    virtual ~EffectGUIInfo();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a58;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a68;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a78;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a88;
};

// FUNCTION: 0x006A99F0
EffectGUIInfo::EffectGUIInfo() : a58(0u), a68(0.0f), a78(0), a88(false)
{
    SmartData::HashAttrA* attrs = this;
    {
        std::wstring s(L"AbilityID");
        unsigned int key = Crc32Wide(s.MyPtr(), s.size);
        attrs->AddMember(key, &a58);
        attrs->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"RemainingPercent");
        unsigned int key = Crc32Wide(s.MyPtr(), s.size);
        attrs->AddMember(key, &a68);
        attrs->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"RemainingTime");
        unsigned int key = Crc32Wide(s.MyPtr(), s.size);
        attrs->AddMember(key, &a78);
        attrs->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"IsConsideredHostile");
        unsigned int key = Crc32Wide(s.MyPtr(), s.size);
        attrs->AddMember(key, &a88);
        attrs->SetMemberName(&s, key);
    }
}
