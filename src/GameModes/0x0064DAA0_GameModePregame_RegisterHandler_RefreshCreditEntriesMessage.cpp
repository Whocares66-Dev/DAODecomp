// Candidate for 0x0064DAA0 GameModePregame::RegisterHandler_RefreshCreditEntriesMessage.
#include <vector>
namespace RegistryDeclarations {
#include "MessageRegistry.h"
}
#include "RefreshCreditEntriesMessage.h"
namespace ObserverDeclarations {
#include "Messages/MessageObserver.h"
}
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Runtime {
namespace SmartData {
class SmartObject : public ObserverDeclarations::Messages::MessageObserver {
public:
    virtual ~SmartObject();
};
}
void* operator_new(unsigned int size);
class GameMode : public SmartData::SmartObject {
public:
    static void* StaticClassInfo();
};
class GameModePregame : public GameMode {
public:
    struct ClassNode { int unk0; void* parent; };
    static ClassNode s_classInfo;
    class GetClassInfo { public: static unsigned s_guard; };
    bool HandleMessage_RefreshCreditEntriesMessage(const RefreshCreditEntriesMessage& msg);
    void RegisterHandler_RefreshCreditEntriesMessage();
};
}
namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<Runtime::GameModePregame, RefreshCreditEntriesMessage, &Runtime::GameModePregame::HandleMessage_RefreshCreditEntriesMessage>::MemberFunctionMessageHandler()
{
    typedef bool (Runtime::GameModePregame::*Fn)(const RefreshCreditEntriesMessage&);
    *(Fn*)&handlerFn = &Runtime::GameModePregame::HandleMessage_RefreshCreditEntriesMessage;
}
} }
Messages::ClassInfo RefreshCreditEntriesMessage::s_classInfo;
Messages::ClassInfo Messages::GameMessage::s_classInfo;
Messages::ClassInfo Messages::Message::s_classInfo;
unsigned RefreshCreditEntriesMessage::GetType::s_guard;
namespace GuardStorage { namespace Messages { struct GameMessage { struct GetType { static unsigned s_guard; }; }; } }
unsigned GuardStorage::Messages::GameMessage::GetType::s_guard;
#define gameMessageTypeGuard GuardStorage::Messages::GameMessage::GetType::s_guard
namespace Runtime {
GameModePregame::ClassNode GameModePregame::s_classInfo;
unsigned GameModePregame::GetClassInfo::s_guard;
// FUNCTION: 0x0064DAA0
void GameModePregame::RegisterHandler_RefreshCreditEntriesMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GameModePregame, RefreshCreditEntriesMessage, &GameModePregame::HandleMessage_RefreshCreditEntriesMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<GameModePregame, RefreshCreditEntriesMessage, &GameModePregame::HandleMessage_RefreshCreditEntriesMessage>();
    if ((RefreshCreditEntriesMessage::GetType::s_guard & 1) == 0) {
        RefreshCreditEntriesMessage::GetType::s_guard |= 1;
        if ((gameMessageTypeGuard & 1) == 0) {
            gameMessageTypeGuard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshCreditEntriesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModePregame::GetClassInfo::s_guard & 1) == 0) {
        GameModePregame::GetClassInfo::s_guard |= 1;
        GameModePregame::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    RegistryDeclarations::MessageRegistry* reg = (RegistryDeclarations::MessageRegistry*)this;
    reg->Register((unsigned int*)&GameModePregame::s_classInfo, (unsigned int*)&RefreshCreditEntriesMessage::s_classInfo, (unsigned int)h);
}
}
