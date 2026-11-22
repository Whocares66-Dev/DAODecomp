// The registry's legacy send facade is distinct from the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// Declare the executable's lazy type guards alongside the header's type data.
#define s_classInfo s_classInfo; struct GetType { static int s_guard; }
#include "PrevPageMessage.h"
#undef s_classInfo
#include "Messages/Private/MessageHandler.h"
// This translation unit needs the registration members as well as the
// receiver-only declaration supplied for the template catalogue.
#define GameMode GameModeReceiver
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameMode

int Stub_ReturnTrue_4();
void* operator_new(unsigned int size);
class GameMode {
public:
    bool HandleMessage(const PrevPageMessage& msg);
    void RegisterHandler_PrevPageMessage();
    static void* StaticClassInfo();
};

inline Messages::Private::MessageHandler::MessageHandler() {}

// FUNCTION: 0x00694A60
void GameMode::RegisterHandler_PrevPageMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameMode, PrevPageMessage, &GameMode::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct TargetValue { void* fn; int adj; } v;
        v.fn = (void*)Stub_ReturnTrue_4;
        v.adj = 0;
        *(TargetValue*)&h->handlerFn = v;
    } else {
        h = 0;
    }
    if ((PrevPageMessage::GetType::s_guard & 1) == 0) {
        PrevPageMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PrevPageMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)GameMode::StaticClassInfo(), (unsigned int*)&PrevPageMessage::s_classInfo, (unsigned int)h);
}
