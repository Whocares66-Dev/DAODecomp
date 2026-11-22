// The legacy registry's Messages utility predates the Messages namespace.
#define Messages LegacyMessages
#include "MessageRegistry.h"
#undef Messages
// Receiver-only declarations in this template header are kept separate from
// the registration metadata declarations below.
#define GameMode GameModeReceiver
#define GameModeDead GameModeDeadReceiver
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeDead
#undef GameMode
#include "DeathResurrectPartyMessage.h"

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

class GameMode {
public:
    static void* StaticClassInfo();
};
class GameModeDead : public GameMode {
public:
    struct ClassNode { int unk0; void* parent; };
    static ClassNode s_classInfo;
    struct GetClassInfo { static int s_guard; };
    static bool __stdcall HandleMessage_DeathResurrectPartyMessage(void* message);
    void RegisterHandler_DeathResurrectPartyMessage();
};
GameModeDead::ClassNode GameModeDead::s_classInfo;

// FUNCTION: 0x0076E4C0
void GameModeDead::RegisterHandler_DeathResurrectPartyMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeDeadReceiver, DeathResurrectPartyMessage, &GameModeDeadReceiver::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        struct Target { bool (__stdcall *fn)(void*); int adj; };
        Target v;
        v.fn = &GameModeDead::HandleMessage_DeathResurrectPartyMessage;
        v.adj = 0;
        p->Handler::MemberFunctionMessageHandler();
        *(Target*)&p->handlerFn = v;
        h = p;
    } else {
        h = 0;
    }
    if ((DeathResurrectPartyMessage::GetType::s_guard & 1) == 0) {
        DeathResurrectPartyMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeathResurrectPartyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeDead::GetClassInfo::s_guard & 1) == 0) {
        GameModeDead::GetClassInfo::s_guard |= 1;
        GameModeDead::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeDead::s_classInfo, (unsigned int*)&DeathResurrectPartyMessage::s_classInfo, (unsigned int)h);
}
