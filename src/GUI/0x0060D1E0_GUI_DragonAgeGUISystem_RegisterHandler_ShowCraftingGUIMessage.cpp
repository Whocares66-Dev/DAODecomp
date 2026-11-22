// The observer and registry headers describe different legacy vector interfaces.
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "ShowCraftingGUIMessage.h"
// The handler header supplies callback interfaces rather than receiver layouts.
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

void* operator_new(unsigned int size);
extern unsigned int DAT_00C1D264;
inline Messages::Private::MessageHandler::MessageHandler() {}

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
namespace GUI {
class GUISystem {
public:
    struct GetClassInfo { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
};
class DragonAgeGUISystem : public GUISystem, public Messages::Observer {
public:
    struct GetClassInfo { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    void RegisterHandler_ShowCraftingGUIMessage();
    bool HandleMessage_ShowCraftingGUIMessage(const ShowCraftingGUIMessage& message);
};
}

template<> inline Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    ShowCraftingGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const ShowCraftingGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage;
}

// FUNCTION: 0x0060D1E0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowCraftingGUIMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
        ShowCraftingGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage> Handler;
    Handler* h = new Handler;
    if ((ShowCraftingGUIMessage::GetType::s_guard & 1) == 0) {
        ShowCraftingGUIMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowCraftingGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUI::DragonAgeGUISystem::GetClassInfo::s_guard & 1) == 0) {
        GUI::DragonAgeGUISystem::GetClassInfo::s_guard |= 1;
        if ((GUI::GUISystem::GetClassInfo::s_guard & 1) == 0) {
            GUI::GUISystem::GetClassInfo::s_guard |= 1;
            GUI::GUISystem::s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
                                       (unsigned int*)&ShowCraftingGUIMessage::s_classInfo, (unsigned int)h);
}
