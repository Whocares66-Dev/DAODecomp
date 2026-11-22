// Candidate for 0x00611600 GUI::DragonAgeGUISystem::RegisterHandler_PushGUIScreenMessage.

// Isolate the registry's legacy send facade from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "PushGUIScreenMessage.h"
// The template header lists callbacks without the receiver's layout.
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

typedef Messages::ClassInfo ClassInfo;

void* operator_new(unsigned int size);

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {
class GUISystem {
public:
    static ClassInfo s_classInfo;
};

class SecondBase {
public:
    int unkB;
};

class FirstBase {
public:
    int unkA;
};

class DragonAgeGUISystem : public FirstBase, public SecondBase {
public:
    static ClassInfo s_classInfo;
    bool HandleMessage_PushGUIScreenMessage(const PushGUIScreenMessage& message);
    void RegisterHandler_PushGUIScreenMessage();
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
extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x00611600
void GUI::DragonAgeGUISystem::RegisterHandler_PushGUIScreenMessage() {
    Handler* raw = (Handler*)operator_new(0x10);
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
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUI::GUISystem::s_classInfo.parent = (ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo, (unsigned int*)&PushGUIScreenMessage::s_classInfo, (unsigned int)h);
}
