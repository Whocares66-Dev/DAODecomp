void* operator_new(unsigned int size);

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
    int unk4;
    int unk8;
    int unkC;
    int unk10;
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
class AttrA {
public:
    virtual void* GetOwner();
    virtual ~AttrA();
};

class AttrB {
public:
    virtual ~AttrB();
    int unk4;
};

class SmartObject : public Messages::MessageObserver, public AttrA, public AttrB {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    int pad28[(0x58 - 0x28) / 4];
};
}

class PRCGUIShared : public SmartData::SmartObject {
public:
    PRCGUIShared(const PRCGUIShared& src) : SmartObject(src) {
        flag58 = src.flag58;
    }
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PRCGUIShared();
    unsigned char flag58;
};

// FUNCTION: 0x004B3BF0
void* PRCGUIShared::Clone()
{
    return new PRCGUIShared(*this);
}
