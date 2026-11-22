// Candidate for 0x0061B830 GUI::GUIPurchaseConfirm::RegisterHandler_ConfirmPurchaseMessage.

#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#define GUIPurchaseConfirm GUIPurchaseConfirmCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIPurchaseConfirm
#include "ConfirmPurchaseMessage.h"

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class MultiBase {
public:
    virtual void unkB();
};
class GUIPurchaseConfirm : public GUIScene, public MultiBase {
public:
    struct GetClassInfo { static unsigned s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_ConfirmPurchaseMessage(const ConfirmPurchaseMessage& message);
    void RegisterHandler_ConfirmPurchaseMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPurchaseConfirm,
    ConfirmPurchaseMessage, &GUI::GUIPurchaseConfirm::HandleMessage_ConfirmPurchaseMessage> PurchaseHandler;
template<> inline PurchaseHandler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUIPurchaseConfirm::*Callback)(const ConfirmPurchaseMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIPurchaseConfirm::HandleMessage_ConfirmPurchaseMessage;
}

void* operator_new(unsigned int size);

// FUNCTION: 0x00724AF0
void GUI::GUIPurchaseConfirm::RegisterHandler_ConfirmPurchaseMessage() {
    typedef PurchaseHandler Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(ConfirmPurchaseMessage::GetType::s_guard & 1)) {
        ConfirmPurchaseMessage::GetType::s_guard |= 1;
        ConfirmPurchaseMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUIPurchaseConfirm::GetClassInfo::s_guard & 1)) {
        GUI::GUIPurchaseConfirm::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (Messages::ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&ConfirmPurchaseMessage::s_classInfo, (unsigned int)h);
}


