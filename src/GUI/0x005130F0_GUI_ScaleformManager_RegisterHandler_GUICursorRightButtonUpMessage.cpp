// Candidate for 0x005130F0 GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonUpMessage
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUICursorRightButtonUpMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/MessageReceiver.h"

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }
inline Messages::Private::MessageHandler::MessageHandler() {}

#define Messages MessageRegistryMessages
#include "MessageRegistry.h"
#undef Messages

// This entry point supplements the minimal receiver declaration in the shared header.
namespace Registration {
class ScaleformManager : public GUI::ScaleformManager {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned int s_guard; };
    void RegisterHandler_GUICursorRightButtonUpMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
    GUICursorRightButtonUpMessage,
    &GUI::ScaleformManager::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorRightButtonUpMessage&);
        bool (__thiscall *address)(void*, void*);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage;
    scaleformHandlerFn = fn.address;
}

// FUNCTION: 0x005130F0
void Registration::ScaleformManager::RegisterHandler_GUICursorRightButtonUpMessage() {
    Handler* h = (Handler*)operator_new(8);
    if (h) {
        h = new (h) Handler();
    } else {
        h = 0;
    }
    if ((GUICursorRightButtonUpMessage::GetType::s_guard & 1) == 0) {
        GUICursorRightButtonUpMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorRightButtonUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((ScaleformManager::GetClassInfo::s_guard & 1) == 0) {
        ScaleformManager::GetClassInfo::s_guard |= 1;
        ScaleformManager::s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(reinterpret_cast<unsigned int*>(&ScaleformManager::s_classInfo),
        reinterpret_cast<unsigned int*>(&GUICursorRightButtonUpMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
