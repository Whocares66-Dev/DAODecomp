namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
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
}

namespace ECBase { template<class K, class V, class P> class ECHashMap; template<class T> class ECHashParams; }
namespace SmartData {
class IAttribute;
struct NamedMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const Attribute& other) throw();
    int pad[4];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class AttrExtra {
public:
    virtual ~AttrExtra();
};

class SmartObject : public Messages::MessageReceiver, public Messages::Observer, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrExtra {
public:
};

struct IndexedPointerMemberLookup;
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;



class TokenStringObserver : public Messages::Observer {
public:
    TokenStringObserver(const TokenStringObserver& other);
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    ~TokenStringObserver();
    int pad[12];
};

class TokenStringNotifier : public TokenStringObserver {
public:
    TokenStringNotifier(const TokenStringNotifier& other) : TokenStringObserver(other) {
        f44 = other.f44;
        f48 = other.f48;
    }
    int f44;
    int f48;
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnNotify(void* message);
    int pad[39];
};

class FilteredGroupedItemView;

class GUIInventory : public GUIScene {
public:
    GUIInventory(const GUIInventory& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    int unkC0;
    SmartData::TokenStringNotifier n0C4;
    SmartData::TokenStringNotifier n110;
    SmartData::TokenStringNotifier n15C;
    SmartData::TokenStringNotifier n1A8;
    int unk1F4;
    unsigned char unk1F8;
    SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1FC;
    SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr20C;
    SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr21C;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr22C;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr23C;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr24C;
};
}

// FUNCTION: 0x007327C0
GUI::GUIInventory::GUIInventory(const GUIInventory& other)
    : GUIScene(other),
      unkC0(other.unkC0),
      n0C4(other.n0C4),
      n110(other.n110),
      n15C(other.n15C),
      n1A8(other.n1A8),
      unk1F4(other.unk1F4),
      unk1F8(other.unk1F8),
      attr1FC(other.attr1FC),
      attr20C(other.attr20C),
      attr21C(other.attr21C),
      attr22C(other.attr22C),
      attr23C(other.attr23C),
      attr24C(other.attr24C)
{
}

