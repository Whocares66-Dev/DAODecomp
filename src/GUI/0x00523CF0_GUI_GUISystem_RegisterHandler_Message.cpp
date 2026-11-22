// The registry carries a legacy global send facade alongside the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// Preserve the receiver layout while importing the template and its overload list.
#define GUISystem GUISystemHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
namespace GUI {
struct ClassNode { int unk0; void* parent; };
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };
class GUISystem : public StubBaseA, public StubBaseB {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_Message(const Messages::Message& message);
    void RegisterHandler_Message();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
ClassNode GUISystem::s_classInfo;
}
namespace Messages {
struct MessageClassNode { int unk0; void* parent; };
class Message { public: static MessageClassNode s_classInfo; };
}
inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<GUI::GUISystem, Messages::Message,
    &GUI::GUISystem::HandleMessage_Message>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUISystem::*HandlerFn)(const Messages::Message&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::GUISystem::HandleMessage_Message;
}
} }

// FUNCTION: 0x00523CF0
void GUI::GUISystem::RegisterHandler_Message()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUISystem, Messages::Message,
        &GUISystem::HandleMessage_Message> Handler;
    Handler* h = new Handler;
    GetClassInfo();
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&Messages::Message::s_classInfo), reinterpret_cast<unsigned int>(h));
}

