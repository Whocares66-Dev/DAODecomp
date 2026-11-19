// Candidate for 0x00611600 GUI::DragonAgeGUISystem::RegisterHandler_PushGUIScreenMessage.

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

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

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class PushGUIScreenMessage {
public:
    static ClassInfo s_classInfo;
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
    bool HandleMessage_PushGUIScreenMessage(void* message);
    void RegisterHandler_PushGUIScreenMessage();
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
    int unk4;
    bool (GUI::DragonAgeGUISystem::*fn)(void*);
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn(f) {}
};
}
}

class MessageRegistry {
public:
    void Register(ClassInfo* dragonInfo, ClassInfo* pushInfo, Messages::Private::MemberFunctionMessageHandler* handler);
};

extern int DAT_00c313e0;
extern int DAT_00c1d264;
extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x00611600
void GUI::DragonAgeGUISystem::RegisterHandler_PushGUIScreenMessage() {
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(void*);
    Messages::Private::MemberFunctionMessageHandler* raw =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    Messages::Private::MemberFunctionMessageHandler* h;
    if (raw) {
        HandlerFn fp = &GUI::DragonAgeGUISystem::HandleMessage_PushGUIScreenMessage;
        raw->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(fp);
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
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &PushGUIScreenMessage::s_classInfo, h);
}
