#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
};

namespace Private {
class MemberFunctionMessageHandler;
}
}

namespace Messages {

}

namespace SmartData {
class StubAttr {
public:
    int unk0;
};
class SmartObject : public Messages::Observer, public StubAttr {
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
    __forceinline void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    bool HandleMessage_ForceInventoryRefreshMessage(void* msg);
    void RegisterHandler_PartyBackpackChangedMessage();
};
}

GUI::GUIInventory::ClassNode GUI::GUIInventory::s_classInfo;

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
    int unk4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUIInventory::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (GUI::GUIInventory::*fn)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(void* ownerNode, void* msgNode, void* handler);
};

class PartyBackpackChangedMessage {
public:
    struct ClassNode {
        int id;
        void* parent;
    };
    static ClassNode s_classInfo;
    __forceinline static ClassNode* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

PartyBackpackChangedMessage::ClassNode PartyBackpackChangedMessage::s_classInfo;

// FUNCTION: 0x00731DB0
void GUI::GUIInventory::RegisterHandler_PartyBackpackChangedMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUIInventory::HandleMessage_ForceInventoryRefreshMessage);
    PartyBackpackChangedMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUIInventory::s_classInfo, &PartyBackpackChangedMessage::s_classInfo, h);
}
