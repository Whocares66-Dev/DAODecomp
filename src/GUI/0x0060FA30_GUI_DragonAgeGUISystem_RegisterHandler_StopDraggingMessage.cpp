#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/StopDraggingMessage.h"

#include "IGUISystem.h"
namespace GUI {
struct ClassNode { int unk0; void* parent; };
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };

Messages::ClassInfo StopDraggingMessage::s_classInfo;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::StopDraggingMessage, &GUI::DragonAgeGUISystem::HandleMessage_StopDraggingMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const GUI::StopDraggingMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_StopDraggingMessage;
}
}}
__forceinline void* StopDraggingType() {
    typedef struct GUI::StopDraggingMessage::GetType TypeGuard;
    if ((TypeGuard::s_guard & 1) == 0) {
        TypeGuard::s_guard |= 1;
        GUI::StopDraggingMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::StopDraggingMessage::s_classInfo;
}

// FUNCTION: 0x0060FA30
void GUI::DragonAgeGUISystem::RegisterHandler_StopDraggingMessage()
{
    Handler* h = new Handler();
    StopDraggingType();
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&StopDraggingMessage::s_classInfo, (unsigned int)h);
}
