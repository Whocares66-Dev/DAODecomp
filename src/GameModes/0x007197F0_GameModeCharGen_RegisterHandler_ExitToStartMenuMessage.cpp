// Candidate for 0x007197F0 GameModeCharGen::RegisterHandler_ExitToStartMenuMessage.

#include <string.h>
#include "Messages/Observer.h"
// The registry retains separate legacy container and sender declarations.
#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
#include "ExitToStartMenuMessage.h"
// These abbreviated receiver declarations are superseded by the full layouts below.
#define GameMode GameModeHandlerOverloads
#define GameModeCharGen GameModeCharGenHandlerOverloads
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeCharGen
#undef GameMode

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
    static Messages::ClassInfo* StaticClassInfo();
    int pad0[(0x5c - 0x24) / 4];
    int modeNumber;
    int pad1[(0x84 - 0x60) / 4];
};

class __multiple_inheritance GameModeCharGen : public GameMode {
public:
    GameModeCharGen(int a, int b);
    GameModeCharGen(const GameModeCharGen& other);
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCharGen();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual unsigned char IsFinished();
    virtual int IsInterruptible();
    bool HandleMessage_ExitToStartMenuMessage(const ExitToStartMenuMessage& message);
    void RegisterHandler_ExitToStartMenuMessage();

    bool levelUp;
    bool wasPaused;
    bool finished;

    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, ExitToStartMenuMessage, &GameModeCharGen::HandleMessage_ExitToStartMenuMessage> ExitToStartHandler;

inline Messages::Private::MessageHandler::MessageHandler() {}

template<> inline ExitToStartHandler::MemberFunctionMessageHandler()
{
    bool (GameModeCharGen::*method)(const ExitToStartMenuMessage&) = &GameModeCharGen::HandleMessage_ExitToStartMenuMessage;
    memcpy(&handlerFn, &method, sizeof(method));
}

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
    reg->Register((unsigned int*)&GameModeCharGen::s_classInfo, (unsigned int*)&ExitToStartMenuMessage::s_classInfo, (unsigned int)h);
}

