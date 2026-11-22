#include "ShowAllGuiLabelsMessage.h"
// The legacy registry sender shares its name with the message namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Registration {
class GameMode {
public:
    static void* StaticClassInfo();
};
class GameModeGUI {
public:
    bool HandleMessage_ShowAllGuiLabelsMessage(void* message);
    void RegisterHandler_ShowAllGuiLabelsMessage();
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static int s_guard; };
};
}

// The base message header omits its lazy type initialization guard.
extern int DAT_00c1d264;

// FUNCTION: 0x00718CA0
void Registration::GameModeGUI::RegisterHandler_ShowAllGuiLabelsMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<::GameModeGUI, ShowAllGuiLabelsMessage, &::GameModeGUI::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameModeGUI::*pm)(void*) = &GameModeGUI::HandleMessage_ShowAllGuiLabelsMessage;
        struct MemberPointer { void* fn; int adj; } v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *reinterpret_cast<MemberPointer*>(&p->handlerFn) = v;
        h = p;
    } else {
        h = 0;
    }
    if ((ShowAllGuiLabelsMessage::GetType::s_guard & 1) == 0) {
        ShowAllGuiLabelsMessage::GetType::s_guard |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowAllGuiLabelsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeGUI::GetClassInfo::s_guard & 1) == 0) {
        GameModeGUI::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&ShowAllGuiLabelsMessage::s_classInfo, (unsigned int)h);
}

