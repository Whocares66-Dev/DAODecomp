#define vector ObserverVector
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef vector
#define GUIStore GUIStoreCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef GUIStore
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
#define Messages RegistryMessageSender
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
#include "SetItemListFilterMessage.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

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
    __forceinline void* GetClassInfo();
    bool HandleMessage_SetItemListFilterMessage(const SetItemListFilterMessage& message);
    void RegisterHandler_SetItemListFilterMessage();
};
}

Messages::ClassInfo SetItemListFilterMessage::s_classInfo;
GUI::GUIStore::ClassNode GUI::GUIStore::s_classInfo;

__forceinline void* GUI::GUIStore::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, SetItemListFilterMessage,
    &GUI::GUIStore::HandleMessage_SetItemListFilterMessage> HandlerT;
template<> inline HandlerT::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIStore::*Callback)(const SetItemListFilterMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIStore::HandleMessage_SetItemListFilterMessage;
}

// FUNCTION: 0x00729C40
void GUI::GUIStore::RegisterHandler_SetItemListFilterMessage()
{
    HandlerT* h;
    void* p = operator_new(0x10);
    if (p != 0) {
        ((HandlerT*)p)->HandlerT::MemberFunctionMessageHandler();
        h = (HandlerT*)p;
    } else {
        h = 0;
    }
    if ((SetItemListFilterMessage::GetType::s_guard & 1) == 0) {
        SetItemListFilterMessage::GetType::s_guard |= 1;
        SetItemListFilterMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::GUIStore::s_classInfo,
        (unsigned int*)&SetItemListFilterMessage::s_classInfo, (unsigned int)h);
}

