#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/UpdateFloatyLayerStageSizeMessage.h"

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
    static Messages::ClassInfo s_classInfo;
};

class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer,
                           public DragonAgeGUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;

    bool HandleMessage_UpdateFloatyLayerStageSizeMessage(const UpdateFloatyLayerStageSizeMessage& message);
    void RegisterHandler_UpdateFloatyLayerStageSizeMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::UpdateFloatyLayerStageSizeMessage, &GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage> Handler;

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::UpdateFloatyLayerStageSizeMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage;
}
}}


extern unsigned DAT_00c335e0;
extern unsigned DAT_00c31624;

// FUNCTION: 0x0060D460
void GUI::DragonAgeGUISystem::RegisterHandler_UpdateFloatyLayerStageSizeMessage()
{
    Handler* h = new Handler;

    if ((UpdateFloatyLayerStageSizeMessage::GetType::s_guard & 1) == 0) {
        UpdateFloatyLayerStageSizeMessage::GetType::s_guard |= 1;
        UpdateFloatyLayerStageSizeMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUISystem::s_classInfo.parent = static_cast<Messages::ClassInfo*>(IGUISystem::StaticClassIdPtr());
        }
        s_classInfo.parent = &GUISystem::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&UpdateFloatyLayerStageSizeMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
