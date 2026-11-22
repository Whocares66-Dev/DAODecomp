#define vector ObserverVector
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef vector
#include "CraftItemMessage.h"
#include "Messages/Private/MessageHandler.h"
// The shared handler header supplies callback-only receiver declarations.
#define GUICrafting GUICraftingCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICrafting
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

void* operator_new(unsigned int size);

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
struct ClassNode {
    int unk0;
    void* parent;
};
class GUICrafting : public GUIScene, public Messages::Observer, public GUICraftingCallbacks {
public:
    virtual void OnNotify(void* message);
    void RegisterHandler_CraftItemMessage();
    bool HandleMessage_CraftItemMessage(const CraftItemMessage& message);
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};
ClassNode GUICrafting::s_classInfo;
}
Messages::ClassInfo CraftItemMessage::s_classInfo;
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICrafting,
    CraftItemMessage, &GUI::GUICrafting::HandleMessage_CraftItemMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    bool (GUI::GUICrafting::*callback)(const CraftItemMessage&) =
        &GUI::GUICrafting::HandleMessage_CraftItemMessage;
    *reinterpret_cast<bool (GUI::GUICrafting::**)(const CraftItemMessage&)>(&handlerFn) = callback;
}

// FUNCTION: 0x007265E0
void GUI::GUICrafting::RegisterHandler_CraftItemMessage()
{
    Handler* h = new Handler;
    if ((CraftItemMessage::GetType::s_guard & 1) == 0) {
        CraftItemMessage::GetType::s_guard |= 1;
        CraftItemMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GUICrafting::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::GUICrafting::s_classInfo,
        (unsigned int*)&CraftItemMessage::s_classInfo, (unsigned int)h);
}
