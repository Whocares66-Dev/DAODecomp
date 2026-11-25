#include "Messages/MessageReceiver.h"
#include "GUI/InvokeCallbackMessage.h"
#include "Messages/Private/MessageHandler.h"
// Import the handler overload declarations while preserving the receiver layout.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MessageRegistry.h"

#include "IGUISystem.h"
namespace GUI {
class StubBaseA { public: int unkA; };
}
#include "GUI/GUISystem.h"
namespace GUI {

class StubBaseB { public: int unkB; };

}
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::InvokeCallbackMessage, &GUI::DragonAgeGUISystem::HandleMessage_InvokeCallbackMessage> Handler;
namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::InvokeCallbackMessage, &GUI::DragonAgeGUISystem::HandleMessage_InvokeCallbackMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const GUI::InvokeCallbackMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_InvokeCallbackMessage;
}
} }

extern int DAT_00c33214;
extern int DAT_00c1d264;

// FUNCTION: 0x0060F130
void GUI::DragonAgeGUISystem::RegisterHandler_InvokeCallbackMessage() {
    Handler* h = new Handler;
    if ((DAT_00c33214 & 1) == 0) {
        DAT_00c33214 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUI::InvokeCallbackMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::InvokeCallbackMessage::s_classInfo, (unsigned int)h);
}

