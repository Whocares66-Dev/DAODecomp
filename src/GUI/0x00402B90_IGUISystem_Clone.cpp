// Candidate for 0x00402B90 IGUISystem::Clone.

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
    SmartObject();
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
    int unk24[13];
};

// FUNCTION: 0x00402B90
void* IGUISystem::Clone()
{
    return new IGUISystem();
}
