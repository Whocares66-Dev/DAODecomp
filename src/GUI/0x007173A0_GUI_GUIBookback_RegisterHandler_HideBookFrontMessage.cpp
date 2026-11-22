// Candidate for 0x007173A0 GUI::GUIBookback::RegisterHandler_HideBookFrontMessage.

#include "Messages/Observer.h"
#include "HideBookFrontMessage.h"
#define GUIBookback GUIBookbackCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIBookback
#include "Messages/Private/MessageHandler.h"
void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

typedef Messages::ClassInfo ClassInfo;
namespace Messages {
class MessageRegistry {
public:
    void Register(ClassInfo* ownerInfo, ClassInfo* msgInfo, void* handler);
};
}
namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
}
namespace GUI {
class GUIBookback : public GUI::GUIScene, public Messages::Observer, public GUIBookbackCallbacks {
public:
    bool HandleMessage_HideBookFrontMessage(const HideBookFrontMessage& message);
    static ClassInfo s_classInfo;
    void RegisterHandler_HideBookFrontMessage();
    struct GetClassInfo {
        static unsigned int s_guard;
    };
};
}
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, HideBookFrontMessage, &GUI::GUIBookback::HandleMessage_HideBookFrontMessage> H;
template<> inline H::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUIBookback::*Fn)(const HideBookFrontMessage&);
    Fn fn = &GUI::GUIBookback::HandleMessage_HideBookFrontMessage;
    *(Fn*)&handlerFn = fn;
}
// FUNCTION: 0x007173A0
void GUI::GUIBookback::RegisterHandler_HideBookFrontMessage()
{
    H* handler;
    H* h = (H*)operator_new(0x10);
    if (h != 0) {
        new (h) H();
        handler = h;
    } else {
        handler = 0;
    }
    if ((HideBookFrontMessage::GetType::s_guard & 1) == 0) {
        HideBookFrontMessage::GetType::s_guard |= 1;
        HideBookFrontMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(&s_classInfo, &HideBookFrontMessage::s_classInfo, handler);
}
