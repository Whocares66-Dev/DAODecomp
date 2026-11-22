#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
// Add the registration members to the shared receiver's callback declarations.
#define HandleMessage(arg) HandleMessage(arg); __if_exists(GUIStore) { __if_not_exists(GUIStore::RegisterHandler_SetBackpackSortMessage) { struct ClassNode { int unk0; void* parent; }; static ClassNode s_classInfo; struct GetClassInfo { static unsigned s_guard; }; void RegisterHandler_SetBackpackSortMessage(); bool HandleMessage_SetBackpackSortMessage(const ::SetBackpackSortMessage&); } }
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef HandleMessage
inline Messages::Private::MessageHandler::MessageHandler() {}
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


}

namespace Messages {

}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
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

// FUNCTION: 0x00729CC0
void GUI::GUIStore::RegisterHandler_SetBackpackSortMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore,
        ::SetBackpackSortMessage, &GUI::GUIStore::HandleMessage_SetBackpackSortMessage> Handler;
    Handler* h;
    void* p = operator_new(0x10);
    if (p != 0) {
        bool (GUI::GUIStore::*pmf)(const ::SetBackpackSortMessage&) = &GUI::GUIStore::HandleMessage_SetBackpackSortMessage;
        ((Handler*)p)->Handler::MemberFunctionMessageHandler();
        struct MemberPointer { void* address; int adjustment; };
        *reinterpret_cast<MemberPointer*>(&((Handler*)p)->handlerFn) = *reinterpret_cast<MemberPointer*>(&pmf);
        h = (Handler*)p;
    } else {
        h = 0;
    }
    if ((SetBackpackSortMessage::GetType::s_guard & 1) == 0) {
        SetBackpackSortMessage::GetType::s_guard = SetBackpackSortMessage::GetType::s_guard | 1;
        SetBackpackSortMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIStore::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIStore::GetClassInfo::s_guard = GUI::GUIStore::GetClassInfo::s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    ((Messages::MessageRegistry*)this)->Register(&s_classInfo, &SetBackpackSortMessage::s_classInfo, h);
}
