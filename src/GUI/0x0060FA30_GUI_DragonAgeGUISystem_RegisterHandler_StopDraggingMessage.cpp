#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem
#include "GUI/StopDraggingMessage.h"

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
namespace GUI {
struct ClassNode { int unk0; void* parent; };
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };
class GUISystem : public StubBaseA, public StubBaseB, public GUISystemCallbacks {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
class DragonAgeGUISystem : public MessageRegistry, public StubBaseA, public StubBaseB, public DragonAgeGUISystemCallbacks {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_StopDraggingMessage(const StopDraggingMessage& message);
    void RegisterHandler_StopDraggingMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
};
ClassNode GUISystem::s_classInfo;
ClassNode DragonAgeGUISystem::s_classInfo;
Messages::ClassInfo StopDraggingMessage::s_classInfo;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::StopDraggingMessage, &GUI::DragonAgeGUISystem::HandleMessage_StopDraggingMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const GUI::StopDraggingMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_StopDraggingMessage;
}
}}
__forceinline void* StopDraggingType() {
    typedef struct GUI::StopDraggingMessage::GetType TypeGuard;
    if ((TypeGuard::s_guard & 1) == 0) {
        TypeGuard::s_guard |= 1;
        GUI::StopDraggingMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::StopDraggingMessage::s_classInfo;
}

// FUNCTION: 0x0060FA30
void GUI::DragonAgeGUISystem::RegisterHandler_StopDraggingMessage()
{
    Handler* h = new Handler();
    StopDraggingType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&StopDraggingMessage::s_classInfo, (unsigned int)h);
}
