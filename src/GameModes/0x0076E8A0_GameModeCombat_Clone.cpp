// Candidate for 0x0076E8A0 GameModeCombat::Clone.

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad0;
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
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};

class Observable {
public:
    virtual ~Observable();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers();
};
}

namespace SmartData {
class AttrRoot {
public:
    virtual void* GetOwner();
    virtual ~AttrRoot();
};

class SmartObject : public Messages::MessageObserver, public AttrRoot, public Messages::Observable {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    int pad0[(0x58 - 0x24) / 4];
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual bool AcceptData(void* data);
    virtual void Enter();
    int pad0[(0x84 - 0x58) / 4];
};

// keeps its own GameModeExplore: C2555 'GameModeCombat::RegisterClass': overriding virtual function return type differs and is not covariant from 'GameModeExplore::RegisterClass'
class GameModeExplore : public GameMode {
public:
    GameModeExplore(const GameModeExplore& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void Enter();
    int pad1[(0x700 - 0x84) / 4];
};

class GameModeCombat : public GameModeExplore {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void Enter();
};

// FUNCTION: 0x0076E8A0
void* GameModeCombat::Clone()
{
    return new GameModeCombat(*this);
}
