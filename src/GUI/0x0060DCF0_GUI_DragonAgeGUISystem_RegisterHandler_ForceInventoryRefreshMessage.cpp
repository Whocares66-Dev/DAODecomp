#include "GUI/ForceInventoryRefreshMessage.h"
// The shared template supplies minimal receiver overload lists, not their layouts.
#define DragonAgeGUISystem DragonAgeGUISystemHandlerDeclarations
#define GUISystem GUISystemHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem
// The registry header's legacy send facade conflicts with namespace Messages.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

void* __cdecl operator_new(unsigned int size);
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

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {
class GUISystem {
public:
    static ClassInfo s_classInfo;
    static ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
ClassInfo GUISystem::s_classInfo;

class MsgBaseA {
public:
    virtual void vfA() {}
};
class MsgBaseB {
public:
    virtual void vfB() {}
};

class DragonAgeGUISystem : public MsgBaseA, public MsgBaseB {
public:
    static ClassInfo s_classInfo;
    static ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUISystem::GetClassInfo();
        }
        return &s_classInfo;
    }
    bool HandleMessage_ForceInventoryRefreshMessage(const ForceInventoryRefreshMessage& message);
    void RegisterHandler_ForceInventoryRefreshMessage();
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
    Handler* p = (Handler*)operator_new(0x10);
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
