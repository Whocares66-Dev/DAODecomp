// Candidate for 0x006A9C60 EffectGUIInfo::~EffectGUIInfo.

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct NamedMemberLookup {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int unk[4];
};

class HashAttrA {
public:
    virtual void* GetOwner();
    virtual ~HashAttrA();
};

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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
    int pad[12];
};
}

class EffectGUIInfo : public SmartData::SmartObject {
public:
    virtual ~EffectGUIInfo();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a58;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a68;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a78;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a88;
};

// FUNCTION: 0x006A9C60
EffectGUIInfo::~EffectGUIInfo()
{
}
