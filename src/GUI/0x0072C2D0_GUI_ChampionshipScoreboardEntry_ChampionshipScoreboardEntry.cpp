#include <windows.h>
#undef GetClassInfo
#undef RegisterClass

namespace std {
class wstring {
public:
    int pad2;
    void* ptr;
    int pad0[3];
    unsigned size;
    unsigned capacity;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
class ECString {
public:
    int pad[10];
    ~ECString();
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo() {}
    virtual void* Clone() { return 0; }
    virtual void* RegisterClass() { return 0; }
    virtual void RegisterMessageHandlers() {}
    virtual ~MessageReceiver() {}
    int pad4;
};
class Observer {
public:
    virtual void OnNotify(void* message) {}
    virtual void OnNotifierDestroyed(void* attribute) {}
    virtual ~Observer() {}
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct NamedMemberLookup {};
class ObserverNotification { public: virtual ~ObserverNotification() {} int pad[13]; };
class IAttribute {
public:
    virtual void FindMember() {}
    virtual ~IAttribute() {}
    virtual void HasMember() {}
    virtual void AddMember(unsigned int key, void* value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual unsigned char SetMemberName(void* name, unsigned int key) = 0;
};

template <class T, class L, class S, class N> class Attribute;
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;
template <> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    SmartObject();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject() {}
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad[(sizeof(T) == 1) ? 4 : 10];
    template <class V> Attribute(const V& value);
    ~Attribute();
};
template <> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[4];
    Attribute(const bool& value) throw();
    ~Attribute();
};
}

namespace GUI {
class ChampionshipScoreboardEntry : public SmartData::SmartObject {
public:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field58;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field80;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field90;
public:
    ChampionshipScoreboardEntry();
    virtual ~ChampionshipScoreboardEntry();
};
}

// FUNCTION: 0x0072C2D0
GUI::ChampionshipScoreboardEntry::ChampionshipScoreboardEntry()
    : field58(std::wstring()), field80(false), field90(false)
{
    SmartData::SmartAttribute* attr = this;
    {
        std::wstring name(L"Name");
        void* data = name.ptr;
        if (name.capacity < 8) data = &name.ptr;
        unsigned int key = Crc32Wide(data, name.size);
        attr->AddMember(key, &field58);
        attr->SetMemberName(&name, key);
    }
    {
        std::wstring winner(L"Winner");
        void* data = winner.ptr;
        if (winner.capacity < 8) data = &winner.ptr;
        unsigned int key = Crc32Wide(data, winner.size);
        attr->AddMember(key, &field80);
        attr->SetMemberName(&winner, key);
    }
    {
        std::wstring isPlayer(L"IsPlayer");
        void* data = isPlayer.ptr;
        if (isPlayer.capacity < 8) data = &isPlayer.ptr;
        unsigned int key = Crc32Wide(data, isPlayer.size);
        attr->AddMember(key, &field90);
        attr->SetMemberName(&isPlayer, key);
    }
}
