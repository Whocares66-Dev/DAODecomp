#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
#include "GUI/GoToOnlineProfileMessage.h"  // verified class header (tools/adopt.py)
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace GUI { class DragonAgeGUISystem; }

#include "IGUISystem.h"

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

}

__forceinline void* GUI::GoToOnlineProfileMessage::GetType() {
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}
Messages::ClassInfo GUI::GoToOnlineProfileMessage::s_classInfo;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToOnlineProfileMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    *(bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToOnlineProfileMessage&))&handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage;
}

// FUNCTION: 0x0060D970
void GUI::DragonAgeGUISystem::RegisterHandler_GoToOnlineProfileMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GoToOnlineProfileMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage>* h = new Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GoToOnlineProfileMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage>();
    ((GoToOnlineProfileMessage*)0)->GoToOnlineProfileMessage::GetType();
    void* c = GetClassInfoInline();
    ((MessageRegistry*)this)->Register((unsigned int*)c, (unsigned int*)&GoToOnlineProfileMessage::s_classInfo, (unsigned int)h);
}
