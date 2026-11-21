// Candidate for 0x006EC9B0 PlotTip::PlotTip.

namespace ECBase {
class ECString {
public:
    int pad[10];
};
template <class K, class V, class P> class ECHashMap { public: int pad[4]; };
template <class K> struct ECHashParams { };
class IAttribute;
}

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    __forceinline void* data() const { if (capacity >= 8) return (void*)storage[0]; return (void*)storage; }
    int allocator;
    int storage[4];
    unsigned size;
    unsigned capacity;
};
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct ObjectIDMemberLookup {};
struct InternalStorage {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual void HasMember(); };
class ObserverNotification { public: virtual ~ObserverNotification(); int observers; };

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(void* value);
    ~Attribute();
    int pad[4];
};

template <>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(void* value) throw();
    ~Attribute();
    int pad[4];
};

template <>
class Attribute<ECBase::ECHashMap<unsigned int, ECBase::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void FindMember();
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void* RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    int pad[12];
};

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad[1];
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
    virtual void OnNotify(void*);
    virtual ~MessageObserver();
};
}

typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, ECBase::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> HashAttr;

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, ECBase::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

unsigned int Crc32Wide(void* data, int length);

class PlotTip : public SmartData::SmartObject {
public:
    PlotTip(void* tooltip, unsigned int objectId, bool active);
    virtual ~PlotTip();
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> object;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> tooltip;
    int gap78[6];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> activeQuest;
};

// FUNCTION: 0x006EC9B0
// (HashAttr is SmartData::HashAttr)
PlotTip::PlotTip(void* tip, unsigned int objectId, bool active)
    : object(&objectId), tooltip(tip), activeQuest(&active)
{
    unsigned int h;
    SmartData::HashAttr* m;
    {
        std::wstring s(L"Object");
        h = Crc32Wide(s.data(), s.size);
        m = this;
        m->AddMember(h, &object);
        m->SetMemberName(&s, h);
    }
    {
        std::wstring s(L"Tooltip");
        h = Crc32Wide(s.data(), s.size);
        m = this;
        m->AddMember(h, &tooltip);
        m->SetMemberName(&s, h);
    }
    {
        std::wstring s(L"ActiveQuest");
        h = Crc32Wide(s.data(), s.size);
        m = this;
        m->AddMember(h, &activeQuest);
        m->SetMemberName(&s, h);
    }
}
