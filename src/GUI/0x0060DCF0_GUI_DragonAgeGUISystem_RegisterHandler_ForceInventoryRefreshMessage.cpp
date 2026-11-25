#include "GUI/ForceInventoryRefreshMessage.h"
// The shared template supplies minimal receiver overload lists, not their layouts.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MessageRegistry.h"
using Messages::ClassInfo;

inline Messages::Private::MessageHandler::MessageHandler() {}
ClassInfo Messages::Message::s_classInfo;
ClassInfo GUI::ForceInventoryRefreshMessage::s_classInfo;
inline void* GUI::ForceInventoryRefreshMessage::GetType() {
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

#include "IGUISystem.h"

namespace GUI {

ClassInfo GUISystem::s_classInfo;

class MsgBaseA {
public:
    virtual void vfA() {}
};
class MsgBaseB {
public:
    virtual void vfB() {}
};

ClassInfo DragonAgeGUISystem::s_classInfo;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::ForceInventoryRefreshMessage, &GUI::DragonAgeGUISystem::HandleMessage_ForceInventoryRefreshMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    union {
        bool (GUI::DragonAgeGUISystem::*method)(const GUI::ForceInventoryRefreshMessage&);
        struct { int address; int adjustment; } parts;
    } fn;
    fn.method = &GUI::DragonAgeGUISystem::HandleMessage_ForceInventoryRefreshMessage;
    *reinterpret_cast<__int64*>(&handlerFn) = *reinterpret_cast<__int64*>(&fn.method);
}

// FUNCTION: 0x0060DCF0
void GUI::DragonAgeGUISystem::RegisterHandler_ForceInventoryRefreshMessage()
{
    Handler* p = (Handler*)::operator new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        h = p;
    } else {
        h = 0;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(reinterpret_cast<unsigned int*>(DragonAgeGUISystem::GetClassInfo()),
        reinterpret_cast<unsigned int*>(((ForceInventoryRefreshMessage*)0)->ForceInventoryRefreshMessage::GetType()),
        reinterpret_cast<unsigned int>(h));
}
