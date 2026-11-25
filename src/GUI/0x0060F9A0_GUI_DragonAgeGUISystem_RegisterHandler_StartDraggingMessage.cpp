#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "MessageRegistry.h"
#include "GUI/StartDraggingMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

Messages::ClassInfo StartDraggingMessage::s_classInfo;
}
__forceinline void* GUI::StartDraggingMessage::GetType() {
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::StartDraggingMessage, &GUI::DragonAgeGUISystem::HandleMessage_StartDraggingMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *(bool (GUI::DragonAgeGUISystem::**)(const GUI::StartDraggingMessage&))&handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_StartDraggingMessage;
}
}}

// FUNCTION: 0x0060F9A0
void GUI::DragonAgeGUISystem::RegisterHandler_StartDraggingMessage()
{
    Handler* h = new Handler();
    ((GUI::StartDraggingMessage*)0)->GUI::StartDraggingMessage::GetType();
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&GUI::StartDraggingMessage::s_classInfo, (unsigned int)h);
}
