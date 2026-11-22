// The registry includes a legacy global send facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/MessageReceiver.h"
#include "CharGenAssignAbilityMessage.h"
#include "Messages/Private/MessageHandler.h"
// Retain the receiver hierarchy alongside the header's overload declarations.
#define GUICharGenBase GUICharGenBaseHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase

namespace GUI {
class GUIScene {
public:
    // This class-info query does not consume a receiver in the executable.
    static int* GetClassInfo();
};
class GUICharGenBase : public GUIScene {
public:
    struct GetClassInfo { static unsigned s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_CharGenAssignAbilityMessage(const CharGenAssignAbilityMessage& message);
    void RegisterHandler_CharGenAssignAbilityMessage();
};
}
inline Messages::Private::MessageHandler::MessageHandler() {}
void* __cdecl operator_new(unsigned int size);

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, CharGenAssignAbilityMessage, &GUI::GUICharGenBase::HandleMessage_CharGenAssignAbilityMessage> AbilityHandler;
template<> inline AbilityHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGenBase::*HandlerFn)(const CharGenAssignAbilityMessage&);
    HandlerFn fn = &GUI::GUICharGenBase::HandleMessage_CharGenAssignAbilityMessage;
    *reinterpret_cast<HandlerFn*>(&handlerFn) = fn;
}

// FUNCTION: 0x007FD1C0
void GUI::GUICharGenBase::RegisterHandler_CharGenAssignAbilityMessage()
{
    AbilityHandler* h = new AbilityHandler();
    if ((CharGenAssignAbilityMessage::GetType::s_guard & 1) == 0) {
        CharGenAssignAbilityMessage::GetType::s_guard = CharGenAssignAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAbilityMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
        GUICharGenBase::GetClassInfo::s_guard = GUICharGenBase::GetClassInfo::s_guard | 1;
        GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)&GUICharGenBase::s_classInfo, (unsigned int*)&CharGenAssignAbilityMessage::s_classInfo, (unsigned int)h);
}
