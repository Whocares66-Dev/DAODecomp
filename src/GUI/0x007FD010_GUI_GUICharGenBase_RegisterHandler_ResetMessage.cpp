#include "ResetMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/MessageReceiver.h"
// Import the callback-only receiver separately from the scene declaration.
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MessageRegistry.h"

#include "GUI/GUIScene.h"
namespace GUI {

class GUICharGenBase : public GUIScene {
public:
    struct StaticClassInfo { static unsigned s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_ResetMessage(const ResetMessage& message);
    void RegisterHandler_ResetMessage();
};
}
// The verified GameMessage declaration omits its inline type guard.
extern unsigned DAT_00C1D264;
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase,
    ResetMessage, &GUI::GUICharGenBase::HandleMessage_ResetMessage> ResetHandler;
template<> inline ResetHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGenBase::*Callback)(const ResetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGenBase::HandleMessage_ResetMessage;
}

// FUNCTION: 0x007FD010
void GUI::GUICharGenBase::RegisterHandler_ResetMessage()
{
    ResetHandler* h = new ResetHandler;
    if ((ResetMessage::GetType::s_guard & 1) == 0) {
        ResetMessage::GetType::s_guard = ResetMessage::GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ResetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGenBase::StaticClassInfo::s_guard & 1) == 0) {
        GUICharGenBase::StaticClassInfo::s_guard = GUICharGenBase::StaticClassInfo::s_guard | 1;
        GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)static_cast<Messages::ClassInfo* (*)(...)>(&GUI::GUIScene::GetClassInfo)();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(reinterpret_cast<unsigned int*>(&GUICharGenBase::s_classInfo),
        reinterpret_cast<unsigned int*>(&ResetMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
