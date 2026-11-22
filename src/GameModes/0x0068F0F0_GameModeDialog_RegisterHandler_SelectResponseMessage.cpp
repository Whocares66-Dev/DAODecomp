// The legacy registry facade predates the Messages namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// The message header supplies the layout but omits GameMessage's guard.
// Keep the layout and the executable's static metadata names separate.
#define GameMessage GameMessageLayout
#include "SelectResponseMessage.h"
#undef GameMessage
namespace Messages {
namespace GameMessage {
    extern ClassInfo s_classInfo;
    namespace GetType { extern int s_guard; }
}
}
#include "Messages/Private/MessageHandler.h"
// These receiver-only declarations are not the receiver class layouts.
#define GameMessage GameMessageLayout
#define GameMode HeaderGameMode
#define GameModeDialog HeaderGameModeDialog
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeDialog
#undef GameMode
#undef GameMessage

typedef Messages::ClassInfo ClassInfo;
class GameMode {
public:
    static void* StaticClassInfo();
};
class BaseA { public: virtual void unkA(); int a; };
class BaseB { public: virtual void unkB(); int b; };
class GameModeDialog : public BaseA, public BaseB {
public:
    struct GetClassInfo { static int s_guard; };
    static ClassInfo s_classInfo;
    bool HandleMessage_SelectResponseMessage(const SelectResponseMessage& msg);
    void RegisterHandler_SelectResponseMessage();
};

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeDialog, SelectResponseMessage, &GameModeDialog::HandleMessage_SelectResponseMessage> ResponseHandler;
template<> inline ResponseHandler::MemberFunctionMessageHandler()
{
    typedef bool (GameModeDialog::*Function)(const SelectResponseMessage&);
    *reinterpret_cast<Function*>(&handlerFn) = &GameModeDialog::HandleMessage_SelectResponseMessage;
}

// FUNCTION: 0x0068F0F0
void GameModeDialog::RegisterHandler_SelectResponseMessage()
{
    ResponseHandler* handler = new ResponseHandler;
    if ((SelectResponseMessage::GetType::s_guard & 1) == 0) {
        SelectResponseMessage::GetType::s_guard = SelectResponseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectResponseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)&s_classInfo, (unsigned int*)&SelectResponseMessage::s_classInfo, (unsigned int)handler);
}
