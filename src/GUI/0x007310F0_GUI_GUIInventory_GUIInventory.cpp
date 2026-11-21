namespace Messages { class Observable { public: virtual ~Observable(); int observers; }; }
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); };
struct NamedMemberLookup {};
struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class O>
class Attribute {
public:
    ~Attribute();
    int pad[4];
};

template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void FindMember(); };

class TokenStringNotifier {
public:
    ~TokenStringNotifier();
    int pad[0x13];
};
}

namespace Messages {
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    int observed[4];
};

class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad0;
};
class MessageObserver : public MessageReceiver, public Observer {};
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {};
}

class FilteredGroupedItemView;

namespace GUI {
class GUIPaperdoll {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int flags);
    void UnregisterToken();
};

class GUIScene : public SmartData::SmartObject {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIScene();
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* message);
};

class GUIInventory : public GUI::GUIScene {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIInventory();
    virtual void OnShow();
    virtual void Close();
    int padA[(0xC0 - 0x28) / 4];
    GUIPaperdoll* paperdoll;                                                       // 0xC0
    SmartData::TokenStringNotifier tsn0;                                           // 0xC4
    SmartData::TokenStringNotifier tsn1;                                           // 0x110
    SmartData::TokenStringNotifier tsn2;                                           // 0x15C
    SmartData::TokenStringNotifier tsn3;                                           // 0x1A8
    int pad1F4[2];                                                                 // 0x1F4
    SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1FC;  // 0x1FC
    SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a20C;  // 0x20C
    SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a21C;  // 0x21C
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a22C;  // 0x22C
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a23C;  // 0x23C
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a24C;  // 0x24C
};
}

// FUNCTION: 0x007310F0
GUI::GUIInventory::~GUIInventory()
{
    if (paperdoll != 0) {
        paperdoll->UnregisterToken();
        if (paperdoll != 0) {
            paperdoll->vf4(1);
        }
    }
}
