// Candidate for 0x006CBC20 GUI::GUITooltips::~GUITooltips

namespace ECBase {
class ECString { public: char pad[0x28]; };
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
class TlkString { public: int u; };
namespace std { class wstring { public: ~wstring(); int pad[7]; }; }

namespace SmartData {
class NoMemberLookup { public: int unused; };
class NamedMemberLookup { public: int unused; };
class InternalStorage { public: int unused; };
class ObserverNotification { public: int unused; };

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    char pad[0x10];
};

template<class L, class S, class N>
class Attribute<TlkString, L, S, N> {
public:
    ~Attribute();
    char pad[0x34];
};

template<class L, class S, class N>
class Attribute<ECBase::ECString, L, S, N> {
public:
    ~Attribute();
    char pad[0x28];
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
class IAttribute;
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}
namespace Messages {
class Observable {
public:
    virtual void GetOwner3();
    virtual void AddObserver(void* o);
    virtual void RemoveObserver(void* o);
    virtual void NotifyObservers();
};
}
namespace SmartData {
typedef Messages::Observable AttrBaseB;
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBaseB {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad[0xc0 - 0x24];
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
};
class GUITooltips : public GUIScene {
public:
    virtual ~GUITooltips();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unkC0, unkE8, unk110;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk138, unk148, unk158;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk168, unk178, unk188, unk198, unk1A8, unk1B8;
};
}
// FUNCTION: 0x007252B0
GUI::GUITooltips::~GUITooltips() {}
