// Candidate for GUI::GUIDebugOptions::RegisterHandler_TestMessage.
// Isolate the registry's legacy sender class from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "TestMessage.h"
// The catalog supplies receiver overloads, not this receiver's layout.
#define GUIDebugOptions GUIDebugOptionsReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIDebugOptions

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class MultiBase {
public:
    virtual void unkB();
};
class GUIDebugOptions : public GUIScene, public MultiBase {
public:
    struct GetClassInfo { static unsigned s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_TestMessage(const TestMessage& message);
    void RegisterHandler_TestMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIDebugOptions, TestMessage,
    &GUI::GUIDebugOptions::HandleMessage_TestMessage> TestHandler;
template<> inline TestHandler::MemberFunctionMessageHandler()
{
    bool (GUI::GUIDebugOptions::*callback)(const TestMessage&) = &GUI::GUIDebugOptions::HandleMessage_TestMessage;
    *(bool (GUI::GUIDebugOptions::**)(const TestMessage&))&handlerFn = callback;
}

// FUNCTION: 0x0072A970
void GUI::GUIDebugOptions::RegisterHandler_TestMessage() {
    typedef TestHandler Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(TestMessage::GetType::s_guard & 1)) {
        TestMessage::GetType::s_guard |= 1;
        TestMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUIDebugOptions::GetClassInfo::s_guard & 1)) {
        GUI::GUIDebugOptions::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (Messages::ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&TestMessage::s_classInfo, (unsigned int)h);
}

