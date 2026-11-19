// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: all 32 bytes of 0x00401E20 match (0 bytes differ). Layout that works: MessageReceiver (vptr+4 data), Observer at +8 (vptr+0x10-byte vector), Attribute at +0x1c with two vptr bases (+0x1c, +0x20); IGUISystem overrides Clone/RegisterClass; empty out-of-class dtor. Remaining: compiler-generated vector deleting dtor IGUISystem::`vector deleting destructor' at 0x408240 differs by 8 bytes (not this function); probably needs a different vtable/class shape or array-delete use. Not pursued further.
// Candidate for 0x00401E20 IGUISystem::~IGUISystem.

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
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
    int observedPad[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class AttrPrimary {
public:
    virtual ~AttrPrimary();
};

class AttrSecondary {
public:
    virtual ~AttrSecondary();
};

class Attribute : public AttrPrimary, public AttrSecondary {
public:
    virtual ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public Attribute {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class IGUISystem : public SmartData::SmartObject {
public:
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~IGUISystem();
};

// FUNCTION: 0x00401E20
IGUISystem::~IGUISystem() {}
