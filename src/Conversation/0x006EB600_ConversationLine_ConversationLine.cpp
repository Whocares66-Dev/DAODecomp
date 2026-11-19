// Candidate for 0x006EB600 ConversationLine::~ConversationLine.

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
    int observedBegin;
    int observedEnd;
    int observedCap;
    int observedSize;
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

class AttrBaseA {
public:
    virtual ~AttrBaseA();
};

class AttrBaseB {
public:
    virtual ~AttrBaseB();
};

class AttributeBase : public AttrBaseA, public AttrBaseB {
public:
    virtual ~AttributeBase();
};

template <class T, class A, class B, class C>
class Attribute {
public:
    int pad[4];
    ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public AttributeBase {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void* GetOwner();
    virtual ~SmartObject();
};
}

class ConversationLine : public SmartData::SmartObject {
public:
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr78;
    virtual ~ConversationLine();
};

// FUNCTION: 0x006EB600
ConversationLine::~ConversationLine()
{
}
