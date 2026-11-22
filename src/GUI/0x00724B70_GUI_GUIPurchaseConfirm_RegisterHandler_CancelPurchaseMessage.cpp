// Candidate for 0x0061B830 GUI::GUIPurchaseConfirm::RegisterHandler_CancelPurchaseMessage.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "CancelPurchaseMessage.h"
// The shared receiver declaration contains only callback overloads.
#define GUIPurchaseConfirm GUIPurchaseConfirmCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIPurchaseConfirm

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};
class MultiBase {
public:
    virtual void unkB();
};
class GUIPurchaseConfirm : public GUIScene, public MultiBase, public GUIPurchaseConfirmCallbacks {
public:
    struct GetClassInfo { static unsigned s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_CancelPurchaseMessage(const CancelPurchaseMessage& message);
    void RegisterHandler_CancelPurchaseMessage();
};
}
inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

// FUNCTION: 0x00724B70
void GUI::GUIPurchaseConfirm::RegisterHandler_CancelPurchaseMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPurchaseConfirm, CancelPurchaseMessage, &GUI::GUIPurchaseConfirm::HandleMessage_CancelPurchaseMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        bool (GUI::GUIPurchaseConfirm::*callback)(const CancelPurchaseMessage&) = &GUI::GUIPurchaseConfirm::HandleMessage_CancelPurchaseMessage;
        *reinterpret_cast<bool (GUI::GUIPurchaseConfirm::**)(const CancelPurchaseMessage&)>(&((Handler*)mem)->handlerFn) = callback;
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(CancelPurchaseMessage::GetType::s_guard & 1)) {
        CancelPurchaseMessage::GetType::s_guard |= 1;
        CancelPurchaseMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUIPurchaseConfirm::GetClassInfo::s_guard & 1)) {
        GUI::GUIPurchaseConfirm::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo), reinterpret_cast<unsigned int*>(&CancelPurchaseMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}


