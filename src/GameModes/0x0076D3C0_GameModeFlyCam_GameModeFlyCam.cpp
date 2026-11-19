namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver() {}
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer() {}
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver() {}
    virtual void OnNotify(void* message);
};

class Observable {
public:
    virtual ~Observable() {}
    virtual void AddObserver(void* o);
};
}

namespace SmartData {
class Attr {
public:
    virtual void vfAttr();
    virtual ~Attr() {}
};
}

class GameMode : public Messages::MessageObserver, public SmartData::Attr, public Messages::Observable {
public:
    GameMode(int a, void* b);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf24();
    virtual void vf28();
    int unk20[(0x5c - 0x24) / 4];
    int modeNumber;
    int unk60[(0x84 - 0x60) / 4];
};

class GameModeFlyCam : public GameMode {
public:
    GameModeFlyCam(int a, void* b);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeFlyCam();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf28();
};

// FUNCTION: 0x0076D3C0
GameModeFlyCam::GameModeFlyCam(int a, void* b)
    : GameMode(a, b)
{
    modeNumber = 6;
}
