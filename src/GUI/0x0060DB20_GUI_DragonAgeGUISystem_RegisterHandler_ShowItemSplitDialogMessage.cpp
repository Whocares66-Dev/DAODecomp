

#include "Messages/Private/MessageHandler.h"
#include "GUI/ShowItemSplitDialogMessage.h"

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
    static Messages::ClassInfo* StaticClassIdPtr();
};

class GUISystem : public GUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
};

class DragonAgeGUISystem : public GUISystem,
                           public DragonAgeGUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_ShowItemSplitDialogMessage(const ShowItemSplitDialogMessage& message);
    void RegisterHandler_ShowItemSplitDialogMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::ShowItemSplitDialogMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowItemSplitDialogMessage> Handler;

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowItemSplitDialogMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowItemSplitDialogMessage;
}
}}


extern unsigned DAT_00c335e0;
extern unsigned DAT_00c31624;

// FUNCTION: 0x0060DB20
void GUI::DragonAgeGUISystem::RegisterHandler_ShowItemSplitDialogMessage()
{
    Handler* h = new Handler;

    if ((ShowItemSplitDialogMessage::GetType::s_guard & 1) == 0) {
        ShowItemSplitDialogMessage::GetType::s_guard |= 1;
        ShowItemSplitDialogMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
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
        reinterpret_cast<unsigned int*>(&ShowItemSplitDialogMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

