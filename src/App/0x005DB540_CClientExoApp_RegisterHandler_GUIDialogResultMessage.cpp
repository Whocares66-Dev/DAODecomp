// Candidate for 0x005DB540 CClientExoApp::RegisterHandler_GUIDialogResultMessage.

// The legacy registry header names its send facade Messages, which is also
// the namespace used by the message handler headers.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

void* __cdecl operator_new(unsigned int size);

namespace Messages {
class Message { public: static struct ClassInfoStub { int unk0; void* parent; } s_classInfo; };
}

class GUIDialogResultMessage {
public:
    struct ClassInfo { int unk0; void* parent; };
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};

// Registration is a thiscall entry point; the receiver declarations come
// from MemberFunctionMessageHandler.h.
namespace Registration {
class CClientExoApp {
public:
    void RegisterHandler_GUIDialogResultMessage();
    static void* __cdecl StaticClassInfo();
    bool HandleMessage_GUIDialogResultMessage(const ::GUIDialogResultMessage&);
};

}

inline Messages::Private::MessageHandler::MessageHandler() {}

__forceinline void* operator new(unsigned int, void* p) { return p; }

typedef Messages::Private::MemberFunctionMessageHandler<::CClientExoApp, GUIDialogResultMessage, &::CClientExoApp::HandleMessage> DialogHandler;
inline DialogHandler* ConstructHandler(void* storage, bool (Registration::CClientExoApp::*fn)(const GUIDialogResultMessage&))
{
    typedef bool (Registration::CClientExoApp::*HandlerPointer)(const GUIDialogResultMessage&);
    DialogHandler* h = new (storage) DialogHandler();
    *reinterpret_cast<HandlerPointer*>(&h->handlerFn) = fn;
    return h;
}
// FUNCTION: 0x005DB540
void Registration::CClientExoApp::RegisterHandler_GUIDialogResultMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<::CClientExoApp, GUIDialogResultMessage, &::CClientExoApp::HandleMessage> H;
    H* h = (H*)operator_new(0x10);
    if (h != 0) {
        h = ConstructHandler(h, &Registration::CClientExoApp::HandleMessage_GUIDialogResultMessage);
    } else {
        h = 0;
    }
    if (!(GUIDialogResultMessage::GetType::s_guard & 1)) {
        GUIDialogResultMessage::GetType::s_guard |= 1;
        GUIDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register((unsigned int*)Registration::CClientExoApp::StaticClassInfo(), (unsigned int*)&GUIDialogResultMessage::s_classInfo, (unsigned int)h);
}





