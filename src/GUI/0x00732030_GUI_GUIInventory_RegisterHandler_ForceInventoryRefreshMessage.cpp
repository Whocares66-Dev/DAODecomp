#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "GUI/ForceInventoryRefreshMessage.h"
// The template header lists receiver overloads without the scene layout.
#define GUIInventory GUIInventoryHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIInventory

void* __cdecl operator_new(unsigned int size);
ClassInfo Messages::Message::s_classInfo;
ClassInfo GUI::ForceInventoryRefreshMessage::s_classInfo;

namespace GUI {
namespace SmartData {
class SmartObjectBaseA { public: virtual void vf0() {} };
class SmartObjectBaseB { public: virtual void vf1() {} };
class SmartObject : public SmartObjectBaseA, public SmartObjectBaseB {};
}
class GUIScene : public SmartData::SmartObject {
public:
    static void* GetClassInfo();
};
class GUIInventory : public GUIScene {
public:
    struct ClassNode { int unk0; void* parent; };
    static ClassNode s_classInfo;
    static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    bool HandleMessage_ForceInventoryRefreshMessage(const ForceInventoryRefreshMessage& msg);
    void RegisterHandler_ForceInventoryRefreshMessage();
};
GUIInventory::ClassNode GUIInventory::s_classInfo;
}
inline Messages::Private::MessageHandler::MessageHandler() {}
inline void* GUI::ForceInventoryRefreshMessage::GetType() {
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x00732030
void GUI::GUIInventory::RegisterHandler_ForceInventoryRefreshMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUIInventory,
        ForceInventoryRefreshMessage, &GUIInventory::HandleMessage_ForceInventoryRefreshMessage> Handler;
    typedef bool (GUIInventory::*HandlerFn)(const ForceInventoryRefreshMessage&);
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        HandlerFn fn = &GUIInventory::HandleMessage_ForceInventoryRefreshMessage;
        p->Handler::MemberFunctionMessageHandler();
        *reinterpret_cast<HandlerFn*>(&p->handlerFn) = fn;
        h = p;
    } else {
        h = 0;
    }
    ((ForceInventoryRefreshMessage*)0)->ForceInventoryRefreshMessage::GetType();
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)GUIInventory::GetClassInfo(),
        (unsigned int*)&ForceInventoryRefreshMessage::s_classInfo, (unsigned int)h);
}



