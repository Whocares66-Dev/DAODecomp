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
    void* observed[4];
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

class Attr1 {
public:
    virtual void FindMember();
};

class Attr2 {
public:
    virtual void* GetOwner();
};

class Attribute : public Attr1, public Attr2 {
public:
    virtual void FindMember();
    virtual void* GetOwner();
};

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    GameMode(int a, void* b);
    virtual bool AcceptData(void* data);
    virtual ~GameMode();
    char pad[0x5c - sizeof(SmartData::SmartObject)];
    int modeNumber;
    int pad2[2];
    bool disablesSaving;
    bool enablesSaving;
};

class GameModeDead : public GameMode {
public:
    GameModeDead(int a, int b);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeDead();
};

// FUNCTION: 0x0076E0A0
GameModeDead::GameModeDead(int a, int b) : GameMode(a, (void*)b)
{
    modeNumber = 2;
    disablesSaving = true;
    enablesSaving = false;
}
