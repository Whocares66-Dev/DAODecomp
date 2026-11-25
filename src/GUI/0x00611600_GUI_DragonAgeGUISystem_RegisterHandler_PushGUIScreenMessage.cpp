// Candidate for 0x00611600 GUI::DragonAgeGUISystem::RegisterHandler_PushGUIScreenMessage.

#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "PushGUIScreenMessage.h"
// The template header lists callbacks without the receiver's layout.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

typedef Messages::ClassInfo ClassInfo;

#include "IGUISystem.h"

#include "GUI/GUISystem.h"
namespace GUI {

class SecondBase {
public:
    int unkB;
};

class FirstBase {
public:
    int unkA;
};

}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    PushGUIScreenMessage, &GUI::DragonAgeGUISystem::HandleMessage_PushGUIScreenMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *(bool (GUI::DragonAgeGUISystem::**)(const PushGUIScreenMessage&))&handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_PushGUIScreenMessage;
}
}}

extern int DAT_00c313e0;
extern int DAT_00c1d264;

// FUNCTION: 0x00611600
void GUI::DragonAgeGUISystem::RegisterHandler_PushGUIScreenMessage() {
    Handler* raw = (Handler*)::operator new(0x10);
    Handler* h;
    if (raw) {
        raw->Handler::MemberFunctionMessageHandler();
        h = raw;
    } else {
        h = 0;
    }
    if ((DAT_00c313e0 & 1) == 0) {
        DAT_00c313e0 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PushGUIScreenMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&PushGUIScreenMessage::s_classInfo, (unsigned int)h);
}
