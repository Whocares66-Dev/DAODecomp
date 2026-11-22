#include "Messages/Private/MessageHandler.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/SetCursorMessage.h"

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
extern ClassInfoNode DAT_00BF0C2C;
void* operator_new(unsigned int);
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Registration {
class GUISystem : public GUI::GUISystem {
public:
    static ClassInfoNode s_classInfo;
    void RegisterHandler_SetCursorMessage();
    bool HandleMessage_SetCursorMessage(const GUI::SetCursorMessage& message);
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
}
ClassInfoNode Registration::GUISystem::s_classInfo;
ClassInfoNode GUI::SetCursorMessage::s_classInfo;
extern unsigned DAT_00C31628;
__forceinline ClassInfoNode* SetCursorType() {
    if ((DAT_00C31628 & 1) == 0) {
        DAT_00C31628 |= 1;
        GUI::SetCursorMessage::s_classInfo.parent = &DAT_00BF0C2C;
    }
    return &GUI::SetCursorMessage::s_classInfo;
}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUISystem,
    GUI::SetCursorMessage, &GUI::GUISystem::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (Registration::GUISystem::*Fn)(const GUI::SetCursorMessage&);
    Fn fn = &Registration::GUISystem::HandleMessage_SetCursorMessage;
    *(Fn*)&handlerFn = fn;
}
// FUNCTION: 0x00523D50
void Registration::GUISystem::RegisterHandler_SetCursorMessage() {
    Handler* h = new Handler;
    SetCursorType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo,
        (unsigned int*)&GUI::SetCursorMessage::s_classInfo, (unsigned int)h);
}






