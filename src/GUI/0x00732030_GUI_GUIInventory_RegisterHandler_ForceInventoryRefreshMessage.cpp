#include "GUI/GUIScene.h"
#include "GUI/GUIInventory.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "GUI/ForceInventoryRefreshMessage.h"
#include "MessageRegistry.h"
// The template header lists receiver overloads without the scene layout.
#define GUIInventory GUIInventoryHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIInventory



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
    Handler* p = (Handler*)::operator new(0x10);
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
    reg->Register((unsigned int*)GUIInventory::StaticClassInfo(),
        (unsigned int*)&ForceInventoryRefreshMessage::s_classInfo, (unsigned int)h);
}



