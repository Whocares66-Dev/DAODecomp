// Candidate for 0x00512FD0 GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonDownMessage
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUICursorRightButtonDownMessage.h"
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
    void RegisterHandler_GUICursorRightButtonDownMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
    GUICursorRightButtonDownMessage,
    &GUI::ScaleformManager::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorRightButtonDownMessage&);
        bool (__thiscall *address)(void*, void*);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage;
    scaleformHandlerFn = fn.address;
}

extern unsigned int DAT_00C1D264;

// FUNCTION: 0x00512FD0
void Registration::ScaleformManager::RegisterHandler_GUICursorRightButtonDownMessage() {
    Handler* h = (Handler*)operator_new(8);
    if (h) {
        h = new (h) Handler();
    } else {
        h = 0;
    }
    if ((GUICursorRightButtonDownMessage::GetType::s_guard & 1) == 0) {
        GUICursorRightButtonDownMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorRightButtonDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((ScaleformManager::GetClassInfo::s_guard & 1) == 0) {
        ScaleformManager::GetClassInfo::s_guard |= 1;
        ScaleformManager::s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(&ScaleformManager::s_classInfo, &GUICursorRightButtonDownMessage::s_classInfo, h);
}
