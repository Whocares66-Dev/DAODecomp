// Candidate for 0x00718A60 GameModeGUI::RegisterHandler_AreaTransitionMessage.

#include "MessageRegistry.h"
#include "AreaTransitionMessage.h"
// Keep the header's receiver-only declaration separate from the complete receiver below.
#define GameMode GameModeReceiver
#define GameModeGUI GameModeGUIReceiver
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeGUI
#undef GameMode
#include "Messages/Private/MessageHandler.h"

typedef Messages::ClassInfo ClassInfo;

inline Messages::Private::MessageHandler::MessageHandler() {}

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModeGUI : public GameMode {
public:
    GameModeGUI(const GameModeGUI& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual ~GameModeGUI();
    bool HandleMessage(const AreaTransitionMessage& msg);
    bool HandleMessage_AreaTransitionMessage(char* msg);
    void RegisterHandler_AreaTransitionMessage();
    char pad0[0x84 - 4];
    int field84;
    int field88;
    static ClassInfo s_classInfo;
    struct StaticClassInfo {
        static int s_guard;
    };
};

// FUNCTION: 0x00718A60
void GameModeGUI::RegisterHandler_AreaTransitionMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, AreaTransitionMessage, &GameModeGUI::HandleMessage> Handler;
    Handler* p = (Handler*)::operator new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameModeGUI::*pm)(char*) = &GameModeGUI::HandleMessage_AreaTransitionMessage;
        struct HandlerTarget { void* fn; int adj; } v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *(HandlerTarget*)&p->handlerFn = v;
        h = p;
    } else {
        h = 0;
    }
    if ((AreaTransitionMessage::GetType::s_guard & 1) == 0) {
        AreaTransitionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AreaTransitionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeGUI::StaticClassInfo::s_guard & 1) == 0) {
        GameModeGUI::StaticClassInfo::s_guard |= 1;
        GameModeGUI::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeGUI::s_classInfo, (unsigned int*)&AreaTransitionMessage::s_classInfo, (unsigned int)h);
}
