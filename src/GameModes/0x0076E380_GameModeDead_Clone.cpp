// Candidate for 0x0076E380 GameModeDead::Clone.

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
    virtual void f1();
};

class Attr2 {
public:
    virtual void f2();
};

class Attribute : public Attr1, public Attr2 {
public:
    virtual void f1();
    virtual void f2();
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
    GameMode(const GameMode& other);
    virtual bool AcceptData(void* data);
    virtual ~GameMode();
    int pad[(0x84 - 0x24) / 4];
};

class GameModeDead : public GameMode {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeDead();
};

// FUNCTION: 0x0076E380
void* GameModeDead::Clone()
{
    return new GameModeDead(*this);
}
