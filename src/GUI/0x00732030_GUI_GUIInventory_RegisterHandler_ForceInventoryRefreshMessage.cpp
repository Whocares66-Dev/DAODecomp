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

namespace SmartData {
class SmartObjectBaseA {
public:
    virtual void vf0() {}
};
class SmartObjectBaseB {
public:
    virtual void vf1() {}
};
class SmartObject : public SmartObjectBaseA, public SmartObjectBaseB {
};
}

class GUIScene : public SmartData::SmartObject {
public:
    static void* GetClassInfo();
};

class GUIInventory : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    bool HandleMessage_ForceInventoryRefreshMessage(void* msg);
    void RegisterHandler_ForceInventoryRefreshMessage();
};
GUIInventory::ClassNode GUIInventory::s_classInfo;
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    MemberFunctionMessageHandler(bool (GUI::GUIInventory::*f)(void*)) : fn(f) {}
    bool (GUI::GUIInventory::*fn)(void*);
};
}
}

// FUNCTION: 0x00732030
void GUI::GUIInventory::RegisterHandler_ForceInventoryRefreshMessage()
{
    Messages::Private::MemberFunctionMessageHandler* p =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    Messages::Private::MemberFunctionMessageHandler* h;
    if (p != 0) {
        p->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&GUIInventory::HandleMessage_ForceInventoryRefreshMessage);
        h = p;
    } else {
        h = 0;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(GUIInventory::GetClassInfo(), ForceInventoryRefreshMessage::GetType(), h);
}
