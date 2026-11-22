#include "SetBackpackSortMessage.h"  // verified class header (tools/adopt.py)
#define GUIInventory GUIInventoryHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIInventory

inline Messages::Private::MessageHandler::MessageHandler() {}
void* __cdecl operator_new(unsigned int size);

struct ClassNode {
    int unk0;
    void* parent;
};

struct PmfVal {
    void* fn;
    int adj;
};

namespace Messages {
class MessageRegistry {
public:
    void Register(ClassNode* receiverClass, Messages::ClassInfo* messageClass, void* handler);
};

}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIInventory : public GUIScene, public GUIInventoryHandlerInterface {
public:
    static ClassNode s_classInfo;
    __forceinline void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    bool HandleMessage_SetBackpackSortMessage(const SetBackpackSortMessage& msg);
    void RegisterHandler_SetBackpackSortMessage();
};
}

Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo SetBackpackSortMessage::s_classInfo;
ClassNode GUI::GUIInventory::s_classInfo;

// FUNCTION: 0x00732130
void GUI::GUIInventory::RegisterHandler_SetBackpackSortMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUIInventory, SetBackpackSortMessage,
        &GUIInventory::HandleMessage_SetBackpackSortMessage> Handler;
    Handler* h;
    void* p = operator_new(0x10);
    if (p != 0) {
        bool (GUI::GUIInventory::*pmf)(const SetBackpackSortMessage&) = &GUI::GUIInventory::HandleMessage_SetBackpackSortMessage;
        PmfVal v;
        v.fn = *(void**)&pmf;
        v.adj = 0;
        ((Handler*)p)->Handler::MemberFunctionMessageHandler();
        *(PmfVal*)&((Handler*)p)->handlerFn = v;
        h = (Handler*)p;
    } else {
        h = 0;
    }
    if ((SetBackpackSortMessage::GetType::s_guard & 1) == 0) {
        SetBackpackSortMessage::GetType::s_guard = SetBackpackSortMessage::GetType::s_guard | 1;
        SetBackpackSortMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    ((Messages::MessageRegistry*)this)->Register(&GUI::GUIInventory::s_classInfo, &SetBackpackSortMessage::s_classInfo, h);
}
