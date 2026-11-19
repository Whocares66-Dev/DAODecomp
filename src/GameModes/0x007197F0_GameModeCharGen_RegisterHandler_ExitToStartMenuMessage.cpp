// Candidate for 0x007197F0 GameModeCharGen::RegisterHandler_ExitToStartMenuMessage.

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};

class GameMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};
}

class ExitToStartMenuMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

class MessageRegistry {
public:
    void Register(ClassInfo* msgClass, ClassInfo* parentClass, void* handler);
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
}

class MessageObserver : public Messages::Observer {
public:
    virtual void OnNotify(void* message);
};

class AttrBase {
public:
    virtual void* GetOwner();
};

class AttrBase2 {
public:
    virtual void* GetOwner2();
};

class GameMode : public Messages::MessageReceiver, public MessageObserver, public AttrBase, public AttrBase2 {
public:
    GameMode(int arg1, void* camera);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf48();
    static ClassInfo* StaticClassInfo();
    int pad0[(0x5c - 0x24) / 4];
    int modeNumber;
    int pad1[(0x84 - 0x60) / 4];
};

class __multiple_inheritance GameModeCharGen : public GameMode {
public:
    GameModeCharGen(int a, int b);
    GameModeCharGen(const GameModeCharGen& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCharGen();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual unsigned char IsFinished();
    virtual int IsInterruptible();
    bool HandleMessage_ExitToStartMenuMessage(void* message);
    void RegisterHandler_ExitToStartMenuMessage();

    bool levelUp;
    bool wasPaused;
    bool finished;

    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual bool Handle(void* message);
};

#pragma pack(push, 4)
template<class C, class M, bool (C::*F)(void*)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    int unk4;
    bool (C::*fn)(void*);
};
#pragma pack(pop)
}
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, ExitToStartMenuMessage, &GameModeCharGen::HandleMessage_ExitToStartMenuMessage> ExitToStartHandler;

// FUNCTION: 0x007197F0
void GameModeCharGen::RegisterHandler_ExitToStartMenuMessage()
{
    ExitToStartHandler* h = new ExitToStartHandler();
    if ((ExitToStartMenuMessage::GetType::s_guard & 1) == 0) {
        ExitToStartMenuMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ExitToStartMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeCharGen::GetClassInfo::s_guard & 1) == 0) {
        GameModeCharGen::GetClassInfo::s_guard |= 1;
        GameModeCharGen::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(&GameModeCharGen::s_classInfo, &ExitToStartMenuMessage::s_classInfo, h);
}
