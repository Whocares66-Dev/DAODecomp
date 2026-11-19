void* __cdecl operator_new(unsigned int size);

namespace Messages {
struct ClassNode {
    int id;
    void* parent;
};

class Message {
public:
    static ClassNode s_classInfo;
};
ClassNode Message::s_classInfo;
}

class MessageRegistry {
public:
    void Register(void* receiverClass, void* msgClass, void* handler);
};

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {
class ForceInventoryRefreshMessage : public Messages::Message {
public:
    static Messages::ClassNode s_classInfo;
    static Messages::ClassNode* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
Messages::ClassNode ForceInventoryRefreshMessage::s_classInfo;

class GUISystem {
public:
    static Messages::ClassNode s_classInfo;
    static Messages::ClassNode* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
Messages::ClassNode GUISystem::s_classInfo;

class MsgBaseA {
public:
    virtual void vfA() {}
};
class MsgBaseB {
public:
    virtual void vfB() {}
};

class DragonAgeGUISystem : public MsgBaseA, public MsgBaseB {
public:
    static Messages::ClassNode s_classInfo;
    static Messages::ClassNode* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUISystem::GetClassInfo();
        }
        return &s_classInfo;
    }
    bool HandleMessage_ForceInventoryRefreshMessage(void* message);
    void RegisterHandler_ForceInventoryRefreshMessage();
};
Messages::ClassNode DragonAgeGUISystem::s_classInfo;
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn(f) {}
    bool (GUI::DragonAgeGUISystem::*fn)(void*);
};
}
}

// FUNCTION: 0x0060DCF0
void GUI::DragonAgeGUISystem::RegisterHandler_ForceInventoryRefreshMessage()
{
    Messages::Private::MemberFunctionMessageHandler* p =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    Messages::Private::MemberFunctionMessageHandler* h;
    if (p != 0) {
        p->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&DragonAgeGUISystem::HandleMessage_ForceInventoryRefreshMessage);
        h = p;
    } else {
        h = 0;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(DragonAgeGUISystem::GetClassInfo(), ForceInventoryRefreshMessage::GetType(), h);
}
