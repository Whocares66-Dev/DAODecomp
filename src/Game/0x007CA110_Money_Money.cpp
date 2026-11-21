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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace ECBase { template<class K, class V, class P> struct ECHashMap {}; template<class K> struct ECHashParams {}; }
namespace SmartData {
class IAttribute; struct NamedMemberLookup {}; struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
class AttrSub {
public:
    virtual ~AttrSub();
};

class AttrBase {
public:
    virtual void* FindMember();
};

template<class A, class B, class C, class D> class Attribute : public AttrBase, public AttrSub {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    int pad0[(0x58 - 0x24) / 4];
};

template<> class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void Set(int value);
    int Get();
    int unk04[3];
    ~Attribute();
};
}

class Core {
public:
    template<class T> void VectorRemoveValue(const T& value) throw();
};

class DirtyFlaggable {
public:
    virtual ~DirtyFlaggable() {
        s_registry.VectorRemoveValue<void*>((void* const&)this);
    }
    virtual void vf04();
    static Core s_registry;
};

class Money : public SmartData::SmartObject, public DirtyFlaggable {
public:
    virtual ~Money();
    virtual void Save(void* blockRef);
    virtual void SaveEmpty(void* blockRef);
    virtual void Load(void* blockRef);
    void UpdateDenominations();
    unsigned char dirty;
    char pad1[3];
private:
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> gold;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> silver;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> copper;
public:
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> total;
};

// FUNCTION: 0x007CA110
Money::~Money()
{
}
