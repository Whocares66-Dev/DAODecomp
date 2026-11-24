#include "VC8StringOperations.h"
#include <vector>
#include "Messages/Private/MessageHandler.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/SetCursorMessage.h"

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Registration {
class GUISystem : public GUI::GUISystem {
public:
    static Messages::ClassInfo s_classInfo;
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
Messages::ClassInfo Registration::GUISystem::s_classInfo;
Messages::ClassInfo GUI::SetCursorMessage::s_classInfo;
__forceinline Messages::ClassInfo* SetCursorType() {
    if ((GUI::SetCursorMessage::GetType::s_guard & 1) == 0) {
        GUI::SetCursorMessage::GetType::s_guard |= 1;
        GUI::SetCursorMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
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






