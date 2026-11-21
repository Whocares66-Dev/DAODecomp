#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
};

class MessageRegistry {
public:
    void Register(void* receiverClass, void* messageClass, void* handler);
};

class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
}

namespace Messages {

}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIStore : public GUIScene, public Messages::Observer {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    char pad0[0xc0];
    void* attr;
    int pad1[0x2c];
    bool HandleMessage_SetBackpackSortMessage(void* message);
    void RegisterHandler_SetBackpackSortMessage();
};
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUIStore::*f)(void*)) : fn(f) {}
    int unk4;
    bool (GUI::GUIStore::*fn)(void*);
};
}
class SetBackpackSortMessage {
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
}

// FUNCTION: 0x00729CC0
void GUI::GUIStore::RegisterHandler_SetBackpackSortMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* p = operator_new(0x10);
    if (p != 0) {
        bool (GUIStore::*pmf)(void*) = &GUIStore::HandleMessage_SetBackpackSortMessage;
        ((Messages::Private::MemberFunctionMessageHandler*)p)->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(pmf);
        h = (Messages::Private::MemberFunctionMessageHandler*)p;
    } else {
        h = 0;
    }
    if ((Messages::SetBackpackSortMessage::GetType::s_guard & 1) == 0) {
        Messages::SetBackpackSortMessage::GetType::s_guard = Messages::SetBackpackSortMessage::GetType::s_guard | 1;
        Messages::SetBackpackSortMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIStore::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIStore::GetClassInfo::s_guard = GUI::GUIStore::GetClassInfo::s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    ((Messages::MessageRegistry*)this)->Register(&s_classInfo, &Messages::SetBackpackSortMessage::s_classInfo, h);
}
