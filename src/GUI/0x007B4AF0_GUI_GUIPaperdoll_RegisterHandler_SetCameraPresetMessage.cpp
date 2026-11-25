#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageReceiver.h"
#include "MessageRegistry.h"
#include "SetCameraPresetMessage.h"
#define GUIPaperdoll GUIPaperdollCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIPaperdoll


namespace GUI {
struct ClassNode { int unk0; void* parent; };
struct SecondBase {};
class __multiple_inheritance GUIPaperdoll : public SmartData::SmartObject, public SecondBase, public GUIPaperdollCallbacks {
public:
    void RegisterHandler_SetCameraPresetMessage();
    void RegisterMessageHandlers();
    bool HandleMessage_SetCameraPresetMessage(const SetCameraPresetMessage& msg);
    static ClassNode s_classInfo;
    struct StaticClassInfo { static int s_guard; };
    __forceinline static void* GetClassInfoInline() {
        if ((StaticClassInfo::s_guard & 1) == 0) {
            StaticClassInfo::s_guard |= 1;
            s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        return &s_classInfo;
    }
};
ClassNode GUIPaperdoll::s_classInfo;
int GUIPaperdoll::StaticClassInfo::s_guard;
}
Messages::ClassInfo SetCameraPresetMessage::s_classInfo;
unsigned int SetCameraPresetMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}

// FUNCTION: 0x007B4AF0
void GUI::GUIPaperdoll::RegisterHandler_SetCameraPresetMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUIPaperdoll,
        SetCameraPresetMessage, &GUIPaperdoll::HandleMessage_SetCameraPresetMessage> Handler;
    Handler* h = static_cast<Handler*>(::operator new(16));
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        bool (GUIPaperdoll::*callback)(const SetCameraPresetMessage&) = &GUIPaperdoll::HandleMessage_SetCameraPresetMessage;
        *reinterpret_cast<bool (GUIPaperdoll::**)(const SetCameraPresetMessage&)>(&h->handlerFn) = callback;
    } else {
        h = 0;
    }
    if ((SetCameraPresetMessage::GetType::s_guard & 1) == 0) {
        SetCameraPresetMessage::GetType::s_guard |= 1;
        SetCameraPresetMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfoInline();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&SetCameraPresetMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}



