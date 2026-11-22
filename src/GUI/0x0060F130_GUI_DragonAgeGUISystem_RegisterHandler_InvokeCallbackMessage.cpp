#include "Messages/MessageReceiver.h"
#include "GUI/InvokeCallbackMessage.h"
#include "Messages/Private/MessageHandler.h"
// Import the handler overload declarations while preserving the receiver layout.
#define GUISystem GUISystemHandlerDeclarations
#define DragonAgeGUISystem DragonAgeGUISystemHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef DragonAgeGUISystem
#undef GUISystem
// The registry header also declares a legacy global send facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
namespace GUI {
class StubBaseA { public: int unkA; };
class GUISystem : public StubBaseA {
public:
    static Messages::ClassInfo s_classInfo;
};
class StubBaseB { public: int unkB; };
class DragonAgeGUISystem : public GUISystem, public StubBaseB {
public:
    static Messages::ClassInfo s_classInfo;
    char pad0[0x1e0];
    bool HandleMessage_InvokeCallbackMessage(const InvokeCallbackMessage& message);
    void RegisterHandler_InvokeCallbackMessage();
};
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
extern int DAT_00c335e0;
extern int DAT_00c31624;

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
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUI::GUISystem::s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo, (unsigned int*)&GUI::InvokeCallbackMessage::s_classInfo, (unsigned int)h);
}

