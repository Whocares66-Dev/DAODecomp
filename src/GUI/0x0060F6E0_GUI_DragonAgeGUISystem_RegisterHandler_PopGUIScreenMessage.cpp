// Compatibility aliases isolate overlapping legacy header declarations.
#include "PopGUIScreenMessage.h"
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#define Messages RegistryMessageSender
#define vector RegistryVector
#define allocator RegistryAllocator
#include "MessageRegistry.h"
#undef allocator
#undef vector
#undef Messages
#define Observer MessageObserverBaseObserver
#define ClassInfo MessageObserverClassInfo
#include "Messages/MessageObserver.h"
#undef ClassInfo
#undef Observer
#include "Messages/Private/MessageHandler.h"
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

class IGUISystem : public Messages::MessageObserver, public Messages::Observer {
public:
    static void* StaticClassIdPtr();
};
namespace GUI {
class GUISystem : public IGUISystem {
public:
    static Messages::ClassInfo s_classInfo;
    __forceinline static Messages::ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
class DragonAgeGUISystem : public GUISystem {
public:
    static Messages::ClassInfo s_classInfo;
    __forceinline static Messages::ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
    bool HandleMessage_PopGUIScreenMessage(const PopGUIScreenMessage& message);
    void RegisterHandler_PopGUIScreenMessage();
};
}
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    PopGUIScreenMessage, &GUI::DragonAgeGUISystem::HandleMessage_PopGUIScreenMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const PopGUIScreenMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_PopGUIScreenMessage;
}

__forceinline void* Messages::GameMessage::GetType() {
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x0060F6E0
void GUI::DragonAgeGUISystem::RegisterHandler_PopGUIScreenMessage()
{
    Handler* h = new Handler;
    if ((PopGUIScreenMessage::GetType::s_guard & 1) == 0) {
        PopGUIScreenMessage::GetType::s_guard |= 1;
        ((Messages::GameMessage*)0)->Messages::GameMessage::GetType();
        PopGUIScreenMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&PopGUIScreenMessage::s_classInfo, (unsigned int)h);
}


