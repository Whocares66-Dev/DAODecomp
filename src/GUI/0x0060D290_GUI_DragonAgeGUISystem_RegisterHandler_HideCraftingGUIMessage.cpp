#include "HideCraftingGUIMessage.h"
#include "Messages/Private/MessageHandler.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

// The shared receiver declarations expose the callback overloads.
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

namespace GUI {
class GUISystem : public GUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
};
class DragonAgeGUISystem : public GUISystem, public DragonAgeGUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_HideCraftingGUIMessage(const HideCraftingGUIMessage& message);
    void RegisterHandler_HideCraftingGUIMessage();
};
}

typedef GUI::DragonAgeGUISystem Receiver;
typedef bool (Receiver::*Callback)(const HideCraftingGUIMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<Receiver, HideCraftingGUIMessage,
    &Receiver::HandleMessage_HideCraftingGUIMessage> Handler;

inline Messages::Private::MessageHandler::MessageHandler() {}
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<Callback*>(&handlerFn) = &Receiver::HandleMessage_HideCraftingGUIMessage;
}
class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

extern int DAT_00c331e0;
extern int DAT_00c1d264;
extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x0060D290
void GUI::DragonAgeGUISystem::RegisterHandler_HideCraftingGUIMessage()
{
    Handler* h = new Handler();
    if ((DAT_00c331e0 & 1) == 0) {
        DAT_00c331e0 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideCraftingGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUI::GUISystem::s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo, (unsigned int*)&HideCraftingGUIMessage::s_classInfo, (unsigned int)h);
}
