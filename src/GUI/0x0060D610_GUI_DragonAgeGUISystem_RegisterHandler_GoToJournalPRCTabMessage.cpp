#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// Candidate for 0x0060D610 GUI::DragonAgeGUISystem::RegisterHandler_GoToJournalPRCTabMessage.

#include "Messages/Private/MessageHandler.h"
#include "GUI/GoToJournalPRCTabMessage.h"
// Isolate the legacy sender class from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
// The shared header supplies callback declarations, not registration members.
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

void* operator_new(unsigned int size);

namespace GUI {
class GUISystem : public GUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
};
class DragonAgeGUISystem : public DragonAgeGUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    char pad0[0x1e0];
    void RegisterHandler_GoToJournalPRCTabMessage();
    bool HandleMessage_GoToJournalPRCTabMessage(const GoToJournalPRCTabMessage& message);
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToJournalPRCTabMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *(bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToJournalPRCTabMessage&))&handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage;
}
}}

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

extern int DAT_00c3340c;
extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x0060D610
void GUI::DragonAgeGUISystem::RegisterHandler_GoToJournalPRCTabMessage() {
    Handler* h = new Handler();
    if ((DAT_00c3340c & 1) == 0) {
        DAT_00c3340c |= 1;
        GUI::GoToJournalPRCTabMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUI::GUISystem::s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&GUI::GoToJournalPRCTabMessage::s_classInfo, (unsigned int)h);
}

