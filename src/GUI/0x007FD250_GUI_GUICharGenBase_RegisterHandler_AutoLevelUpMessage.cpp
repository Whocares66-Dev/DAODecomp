#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
#include "AutoLevelUpMessage.h"

#define HandleMessage(arg) HandleMessage(arg); __if_exists(GUICharGenBase) { __if_not_exists(GUICharGenBase::RegisterHandler_AutoLevelUpMessage) { void RegisterHandler_AutoLevelUpMessage(); bool HandleMessage_AutoLevelUpMessage(const ::AutoLevelUpMessage&); static Messages::ClassInfo s_classInfo; } }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, AutoLevelUpMessage, &GUI::GUICharGenBase::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    union { bool (GUI::GUICharGenBase::*method)(const AutoLevelUpMessage&); void* address; } fn;
    fn.method = &GUI::GUICharGenBase::HandleMessage_AutoLevelUpMessage;
    struct MemberPointer { void* address; int adjustment; } value;
    value.address = fn.address;
    value.adjustment = 0;
    *reinterpret_cast<MemberPointer*>(&handlerFn) = value;
}

extern unsigned DAT_00c34a90;
extern unsigned DAT_00c1d264;
extern unsigned DAT_00c369a8;
namespace GUI { class GUIScene { public: static void* GetClassInfo(); }; }

// FUNCTION: 0x007FD250
void GUI::GUICharGenBase::RegisterHandler_AutoLevelUpMessage()
{
    Handler* h = new Handler();
    if ((DAT_00c34a90 & 1) == 0) {
        DAT_00c34a90 = DAT_00c34a90 | 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 = DAT_00c1d264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AutoLevelUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00c369a8 & 1) == 0) {
        DAT_00c369a8 = DAT_00c369a8 | 1;
        GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)&GUICharGenBase::s_classInfo, (unsigned int*)&AutoLevelUpMessage::s_classInfo, (unsigned int)h);
}

