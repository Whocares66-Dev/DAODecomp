// Candidate for 0x0069D600 CCPlayer::CCPlayer.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int head;
    void* ptr;
    int b[3];
    unsigned size;
    unsigned capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

namespace ECBase {
template<class K, class V, class P> struct ECHashMap;
template<class K> struct ECHashParams;
}

namespace SmartData {
struct NoMemberLookup;
struct NamedMemberLookup;
struct InternalStorage;
struct ObserverNotification;

class IAttribute {
public:
    virtual void FindMember();
    virtual void Slot1();
    virtual void HasMember();
};

template<class T, class Lookup, class Storage, class Notify>
class Attribute : public IAttribute {
public:
    Attribute(const T& v) throw();
    ~Attribute();
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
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
    int pad4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
};
}

class Attr20 {
public:
    virtual void Slot0();
};

typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> NamedAttr;

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public NamedAttr, public Attr20 {
public:
    SmartObject();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrFloat;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;

class CCParty;

class CCPlayer : public SmartData::SmartObject {
public:
    CCPlayer(void* arg);
    virtual void vf14();
    virtual ~CCPlayer();
    char pad0[0x34];
    CCParty* party;
    int controlledId;
    int playerId;
    AttrFloat attrFloat64;
    int pad64[3];
    AttrBool attrBool74;
    int pad74[3];
    int playTime;
    int unk88;
};

// FUNCTION: 0x0069D600
CCPlayer::CCPlayer(void* arg)
    : party(0), controlledId(-1), playerId(0), attrFloat64(1.0f), attrBool74(false)
{
    playTime = 0;
    unk88 = 0;
    {
        std::wstring name(L"MapZoom");
        void* data = name.ptr;
        if (name.capacity < 8) {
            data = &name.ptr;
        }
        unsigned int key = Crc32Wide(data, name.size);
        NamedAttr* attrs = this;
        attrs->AddMember(key, &attrFloat64);
        attrs->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"LegendVisible");
        void* data = name.ptr;
        if (name.capacity < 8) {
            data = &name.ptr;
        }
        unsigned int key = Crc32Wide(data, name.size);
        NamedAttr* attrs = this;
        attrs->AddMember(key, &attrBool74);
        attrs->SetMemberName(&name, key);
    }
}

