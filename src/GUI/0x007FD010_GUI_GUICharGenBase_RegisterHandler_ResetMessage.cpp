#include "ResetMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/MessageReceiver.h"
// Import the callback-only receiver separately from the scene declaration.
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
// The registry's global send facade conflicts with the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

void* __cdecl operator_new(unsigned int size);
namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUICharGenBase : public GUIScene {
public:
    struct GetClassInfo { static unsigned s_guard; };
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
    if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
        GUICharGenBase::GetClassInfo::s_guard = GUICharGenBase::GetClassInfo::s_guard | 1;
        GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(reinterpret_cast<unsigned int*>(&GUICharGenBase::s_classInfo),
        reinterpret_cast<unsigned int*>(&ResetMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
