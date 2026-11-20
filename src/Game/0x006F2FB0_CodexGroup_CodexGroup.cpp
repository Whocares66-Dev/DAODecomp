struct Stub {
    void* GetAddress_0xC();
};

struct unk_ptr {};

namespace ECBase {
template <class T>
struct ECDynArray {
    void DestroyAll(char freeStorage);
};
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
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
    virtual ~MessageObserver();
};
}

namespace SmartData {
struct NoMemberLookup { };
struct IndexedPointerMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };
struct TlkString { };
struct NamedMemberLookup { };
class IAttribute;

class AttrBase {
public:
    virtual void FindMember();
};

class AttrSub {
public:
    virtual ~AttrSub();
};

template<class T, class L, class S, class N, int Size>
class Attribute : public AttrBase, public AttrSub {
public:
    virtual void FindMember();
    virtual ~Attribute();
    int pad[(Size - 8) / 4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification, 0x3c> {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class CodexGroup : public SmartData::SmartObject {
public:
    virtual ~CodexGroup();
    SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x34> name;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> updated;
    SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x1c> codexList;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> codexGroup;
};

// FUNCTION: 0x006F2FB0
CodexGroup::~CodexGroup()
{
    ((ECBase::ECDynArray<unk_ptr>*)((Stub*)&codexList)->GetAddress_0xC())->DestroyAll(0);
}


