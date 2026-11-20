// Candidate for 0x00727290 GUI::Recipe::~Recipe.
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
    virtual void OnNotify(void* message);
};
}

namespace ECBase {
class ECString {
public:
    char pad0[0x28];
};
struct unk_ptr {};
template<class T> class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
template<class K> struct ECHashParams {};
template<class K, class V, class P> class ECHashMap;
}

namespace GUI {
class Ingredient;
}

namespace SmartData {
struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
class IAttribute;

template<class T, class L, class S, class N> class Attribute {
public:
    ~Attribute();
    ECBase::ECDynArray<void*>* GetAddress_0xC();
};

template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};

class AttrBase2 {
public:
    virtual ~AttrBase2();
    int unk4[0xd];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBase2 {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class Recipe : public SmartData::SmartObject {
public:
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a58;
    char pad58[0x0f];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a68;
    char pad68[0x0f];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a78;
    char pad78[0x0f];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a88;
    char pad88[0x27];
    SmartData::Attribute<ECBase::ECDynArray<Ingredient*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> list;
    char padB0[0x1b];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> aCC;
    char padCC[0x27];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> aF4;
    char padF4[0x27];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a11C;
    char pad11C[0x27];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a144;
    char pad144[0x27];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a16C;
    char pad16C[0x0f];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a17C;
    virtual ~Recipe();
};
}

// FUNCTION: 0x00727290
GUI::Recipe::~Recipe()
{
    list.GetAddress_0xC()->DestroyAll(0);
}


