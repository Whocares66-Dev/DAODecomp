#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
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
class InvokeCallbackMessage {
public:
    static ClassInfo s_classInfo;
};
class StubBaseA { public: int unkA; };
class GUISystem : public StubBaseA {
public:
    static ClassInfo s_classInfo;
};
class StubBaseB { public: int unkB; };
class DragonAgeGUISystem : public GUISystem, public StubBaseB {
public:
    static ClassInfo s_classInfo;
    char pad0[0x1e0];
    bool HandleMessage_InvokeCallbackMessage(void* message);
    void RegisterHandler_InvokeCallbackMessage();
};
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn(f) {}
    int pad4;
    bool (GUI::DragonAgeGUISystem::*fn)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(ClassInfo* dagsInfo, ClassInfo* invokeInfo, Messages::Private::MemberFunctionMessageHandler* handler);
};

extern int DAT_00c33214;
extern int DAT_00c1d264;
extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x0060F130
void GUI::DragonAgeGUISystem::RegisterHandler_InvokeCallbackMessage() {
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_InvokeCallbackMessage);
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
            GUI::GUISystem::s_classInfo.parent = (ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &GUI::InvokeCallbackMessage::s_classInfo, h);
}
