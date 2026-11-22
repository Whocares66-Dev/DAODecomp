// Candidate for 0x0061B830 GUI::GUIPopupLayer::RegisterHandler_ScriptDialogResultMessage.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "ScriptDialogResultMessage.h"
// The shared declaration contains callback overloads without receiver layouts.
#define GUIPopupLayer GUIPopupLayerCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIPopupLayer

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class MultiBase {
public:
    virtual void unkB();
};

class GUIPopupLayer : public GUIScene, public MultiBase {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_ScriptDialogResultMessage(const ScriptDialogResultMessage& message);
    void RegisterHandler_ScriptDialogResultMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPopupLayer,
    ScriptDialogResultMessage, &GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage> PopupHandler;
template<> inline PopupHandler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUIPopupLayer::*Fn)(const ScriptDialogResultMessage&);
    *(Fn*)&handlerFn = &GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage;
}
void* operator_new(unsigned int size);

// FUNCTION: 0x00709A00
void GUI::GUIPopupLayer::RegisterHandler_ScriptDialogResultMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPopupLayer, ScriptDialogResultMessage, &GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(ScriptDialogResultMessage::GetType::s_guard & 1)) {
        ScriptDialogResultMessage::GetType::s_guard |= 1;
        ScriptDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUIPopupLayer::GetClassInfo::s_guard & 1)) {
        GUI::GUIPopupLayer::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (Messages::ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&ScriptDialogResultMessage::s_classInfo, (unsigned int)h);
}
