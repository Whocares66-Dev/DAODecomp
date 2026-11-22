#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/ShowInventoryGUIMessage.h"

// The registry describes a different VC8 vector and a global send facade.
#define std RegistryStd
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std

#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

namespace GUI {
class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class GUISystem : public GUISystemCallbacks {
public:
    static ClassInfo s_classInfo;
};

class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer,
                           public DragonAgeGUISystemCallbacks {
public:
    static ClassInfo s_classInfo;
    bool HandleMessage_ShowInventoryGUIMessage(const ShowInventoryGUIMessage& message);
    void RegisterHandler_ShowInventoryGUIMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::ShowInventoryGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowInventoryGUIMessage> Handler;

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowInventoryGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowInventoryGUIMessage;
}
}}

extern unsigned DAT_00c33238;
extern unsigned DAT_00c335e0;
extern unsigned DAT_00c31624;

// FUNCTION: 0x0060CE80
void GUI::DragonAgeGUISystem::RegisterHandler_ShowInventoryGUIMessage()
{
    Handler* h = new Handler;

    if ((DAT_00c33238 & 1) == 0) {
        DAT_00c33238 |= 1;
        ShowInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUISystem::s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        s_classInfo.parent = &GUISystem::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ShowInventoryGUIMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
