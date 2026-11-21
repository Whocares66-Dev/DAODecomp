#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

class IGUISystem {
public:
    static ClassInfo* StaticClassIdPtr();
};

namespace Messages {

}

namespace GUI {
class GUISystem : public IGUISystem {
public:
    static ClassInfo s_classInfo;
};

class __multiple_inheritance DragonAgeGUISystem : public GUI::GUISystem, public Messages::Observer {
public:
    static ClassInfo s_classInfo;
    char pad0[0x1e0];
    bool HandleMessage_ShowContainerGUIMessage(void* message);
    void RegisterHandler_ShowContainerGUIMessage();
};
}

typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(void*);

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(HandlerFn f) : fn(f) {}
    int unk4;
    HandlerFn fn;
};
}
}

class MessageRegistry {
public:
    void Register(ClassInfo* dragonAgeInfo, ClassInfo* containerInfo, Messages::Private::MemberFunctionMessageHandler* handler);
};

class ShowContainerGUIMessage {
public:
    static ClassInfo s_classInfo;
};

extern int DAT_00c33358;
extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x0060D340
void GUI::DragonAgeGUISystem::RegisterHandler_ShowContainerGUIMessage() {
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        HandlerFn fp = &GUI::DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage;
        ((Messages::Private::MemberFunctionMessageHandler*)mem)->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(fp);
        h = (Messages::Private::MemberFunctionMessageHandler*)mem;
    } else {
        h = 0;
    }
    if ((DAT_00c33358 & 1) == 0) {
        DAT_00c33358 |= 1;
        ShowContainerGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUI::GUISystem::s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &ShowContainerGUIMessage::s_classInfo, h);
}
