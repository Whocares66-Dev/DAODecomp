// Candidate for 0x0070E2A0 GameModeExplore::RegisterHandler_ShowPartyPickerMessage.

// The registry's legacy send facade is unrelated to namespace Messages.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// The template header also supplies minimal receiver declarations; keep these
// separate from the receiver declarations carrying registration metadata below.
#define GameMode TemplateGameMode
#define GameModeExplore TemplateGameModeExplore
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeExplore
#undef GameMode

inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
struct Message {
    static ClassInfo s_classInfo;
};
struct GameMessage {
    static ClassInfo s_classInfo;
    struct GetType { static int s_guard; };
};
struct ShowPartyPickerMessage {
    static ClassInfo s_classInfo;
    struct GetType { static int s_guard; };
};
}

class GameMode {
public:
    static void* StaticClassInfo();
    bool HandleMessage_ShowPartyPickerMessage(void* message);
};

class GameModeExplore : public GameMode {
public:
    bool HandleMessage(const Messages::ShowPartyPickerMessage& msg);
    void RegisterHandler_ShowPartyPickerMessage();
    static ClassInfo s_classInfo;
    struct GetClassInfo { static int s_guard; };
};

// FUNCTION: 0x0070E2A0
void GameModeExplore::RegisterHandler_ShowPartyPickerMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, Messages::ShowPartyPickerMessage, &GameModeExplore::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameMode::*pm)(void*) = &GameMode::HandleMessage_ShowPartyPickerMessage;
        struct HandlerTarget { void* fn; int adj; } v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *(HandlerTarget*)&p->handlerFn = v;
        h = p;
    } else {
        h = 0;
    }
    if ((Messages::ShowPartyPickerMessage::GetType::s_guard & 1) == 0) {
        Messages::ShowPartyPickerMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        Messages::ShowPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&Messages::ShowPartyPickerMessage::s_classInfo, (unsigned int)h);
}
