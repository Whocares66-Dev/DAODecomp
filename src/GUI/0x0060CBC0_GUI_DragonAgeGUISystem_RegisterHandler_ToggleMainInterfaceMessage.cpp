// Candidate for 0x0060CBC0 GUI::DragonAgeGUISystem::RegisterHandler_ToggleMainInterfaceMessage.

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
};


}

namespace GUI {
class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer {
public:
    static ClassInfo s_classInfo;
    char pad0[0x1f4];
    bool HandleMessage_ToggleMainInterfaceMessage(void* message);
    void RegisterHandler_ToggleMainInterfaceMessage();
};
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (GUI::DragonAgeGUISystem::*fn)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(ClassInfo* owner, ClassInfo* msg, Messages::Private::MemberFunctionMessageHandler* handler);
};

class ToggleMainInterfaceMessage {
public:
    static ClassInfo s_classInfo;
};

class GUISystem {
public:
    static ClassInfo s_classInfo;
};

extern int DAT_00c331d0;
extern int DAT_00c1d264;
extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x0060CBC0
void GUI::DragonAgeGUISystem::RegisterHandler_ToggleMainInterfaceMessage() {
    Messages::Private::MemberFunctionMessageHandler* h;
    Messages::Private::MemberFunctionMessageHandler* mem =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (mem) {
        mem->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_ToggleMainInterfaceMessage);
        h = mem;
    } else {
        h = 0;
    }
    if ((DAT_00c331d0 & 1) == 0) {
        DAT_00c331d0 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleMainInterfaceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUISystem::s_classInfo.parent = (ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &ToggleMainInterfaceMessage::s_classInfo, h);
}
