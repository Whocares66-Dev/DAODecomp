// Candidate for 0x00731EB0 GUI::GUIInventory::RegisterHandler_ContainerChangedMessage.

void* operator_new(unsigned int size);
void* operator new(unsigned int size);

namespace Messages {
class Message {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
};

class MessageReceiver {
public:
    virtual void vf0();
    virtual void vf1();
};

class Observer {
public:
    virtual void OnNotify(void* message);
};

class MessageObserver : public MessageReceiver, public Observer {
public:
};
}

class ContainerChangedMessage {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* guiClassInfo, void* msgClassInfo, void* handler);
};

namespace SmartData {
class SmartObject : public Messages::MessageObserver {
public:
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    static void* GetClassInfo();
};

class GUIInventory : public GUI::GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_ContainerChangedMessage(void* msg);
    void RegisterHandler_ContainerChangedMessage();
};
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual void Handle();
    int pad4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    bool (GUI::GUIInventory::*fn)(void*);
    MemberFunctionMessageHandler(bool (GUI::GUIInventory::*f)(void*)) { fn = f; }
};
}
}

Messages::Message::ClassNode Messages::Message::s_classInfo;
GUI::GUIInventory::ClassNode GUI::GUIInventory::s_classInfo;
ContainerChangedMessage::ClassNode ContainerChangedMessage::s_classInfo;
unsigned ContainerChangedMessage::GetType::s_guard;
unsigned GUI::GUIInventory::GetClassInfo::s_guard;

// FUNCTION: 0x00731EB0
void GUI::GUIInventory::RegisterHandler_ContainerChangedMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUIInventory::HandleMessage_ContainerChangedMessage);
    if ((ContainerChangedMessage::GetType::s_guard & 1) == 0) {
        ContainerChangedMessage::GetType::s_guard = ContainerChangedMessage::GetType::s_guard | 1;
        ContainerChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUIInventory::GetClassInfo::s_guard & 1) == 0) {
        GUIInventory::GetClassInfo::s_guard = GUIInventory::GetClassInfo::s_guard | 1;
        GUIInventory::s_classInfo.parent = GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GUIInventory::s_classInfo, &ContainerChangedMessage::s_classInfo, h);
}
