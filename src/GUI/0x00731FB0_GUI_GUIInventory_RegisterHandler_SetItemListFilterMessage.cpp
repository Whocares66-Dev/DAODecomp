#include "SetItemListFilterMessage.h"  // verified class header (tools/adopt.py)
#define GUIInventory GUIInventoryCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef GUIInventory
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
#define Messages RegistryMessageSender
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
void* operator_new(unsigned int size);

namespace Messages {
struct ClassNode {
    int unk0;
    void* parent;
};



}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class MultiBaseStandIn {
};

class GUIInventory : public GUIScene, public MultiBaseStandIn {
public:
    bool HandleMessage_SetItemListFilterMessage(const SetItemListFilterMessage& msg);
    void RegisterHandler_SetItemListFilterMessage();
    static Messages::ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory,
    SetItemListFilterMessage, &GUI::GUIInventory::HandleMessage_SetItemListFilterMessage> InventoryHandler;
template<> inline InventoryHandler::MemberFunctionMessageHandler() {}
__forceinline InventoryHandler* ConstructHandler(InventoryHandler* h,
    bool (GUI::GUIInventory::*callback)(const SetItemListFilterMessage&)) {
    h->InventoryHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::GUIInventory::**)(const SetItemListFilterMessage&)>(&h->handlerFn) = callback;
    return h;
}

// FUNCTION: 0x00731FB0
void GUI::GUIInventory::RegisterHandler_SetItemListFilterMessage()
{
    void* memory = operator_new(sizeof(InventoryHandler));
    InventoryHandler* h;
    if (memory) {
        h = ConstructHandler(static_cast<InventoryHandler*>(memory), &GUIInventory::HandleMessage_SetItemListFilterMessage);
    } else {
        h = 0;
    }
    if ((SetItemListFilterMessage::GetType::s_guard & 1) == 0) {
        SetItemListFilterMessage::GetType::s_guard |= 1;
        SetItemListFilterMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUIInventory::GetClassInfo::s_guard & 1) == 0) {
        GUIInventory::GetClassInfo::s_guard |= 1;
        GUIInventory::s_classInfo.parent = GUIScene::GetClassInfo();
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&SetItemListFilterMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
