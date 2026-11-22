// Candidate for 0x00513210 GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDblClickMessage
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUICursorMiddleButtonDblClickMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/MessageReceiver.h"

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }
inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Messages {
class MessageRegistry {
public:
    void Register(ClassInfo* a, ClassInfo* b, void* handler);
};
}

// This entry point supplements the minimal receiver declaration in the shared header.
namespace Registration {
class ScaleformManager : public GUI::ScaleformManager {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned int s_guard; };
    void RegisterHandler_GUICursorMiddleButtonDblClickMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
    GUICursorMiddleButtonDblClickMessage,
    &GUI::ScaleformManager::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorMiddleButtonDblClickMessage&);
        bool (__thiscall *address)(void*, void*);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage;
    scaleformHandlerFn = fn.address;
}

// FUNCTION: 0x00513210
void Registration::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDblClickMessage() {
    Handler* h = (Handler*)operator_new(8);
    if (h) {
        h = new (h) Handler();
    } else {
        h = 0;
    }
    if ((GUICursorMiddleButtonDblClickMessage::GetType::s_guard & 1) == 0) {
        GUICursorMiddleButtonDblClickMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorMiddleButtonDblClickMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((ScaleformManager::GetClassInfo::s_guard & 1) == 0) {
        ScaleformManager::GetClassInfo::s_guard |= 1;
        ScaleformManager::s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(&ScaleformManager::s_classInfo, &GUICursorMiddleButtonDblClickMessage::s_classInfo, h);
}
