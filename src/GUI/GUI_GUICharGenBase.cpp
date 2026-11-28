#include "GUI/GUIScene.h"
#include "GUI/GUICharGenBase.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
#include "AutoLevelUpMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Messages/MessageReceiver.h"
#include "CharGenAssignAttributeMessage.h"

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, AutoLevelUpMessage,
                                                        &GUI::GUICharGenBase::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGenBase::*Callback)(const ::AutoLevelUpMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGenBase::HandleMessage_AutoLevelUpMessage;
}

// From src/GUI/0x007FD2E0_GUI_GUICharGenBase_RegisterMessageHandlers.cpp
// FUNCTION: 0x007FD2E0
void GUI::GUICharGenBase::RegisterMessageHandlers()
{
    static unsigned char s_registered;
    if (s_registered != 0)
    {
        return;
    }
    s_registered = 1;
    GUICharGenBase *self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_ResetMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_CharGenEndMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAttributeMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAbilityMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_AutoLevelUpMessage();
}

// From
// src/GUI/0x007FD250_GUI_GUICharGenBase_RegisterHandler_AutoLevelUpMessage.cpp
// FUNCTION: 0x007FD250
void GUI::GUICharGenBase::RegisterHandler_AutoLevelUpMessage()
{
    Handler *h = new Handler;
    if ((AutoLevelUpMessage::GetType::s_guard & 1) == 0)
    {
        AutoLevelUpMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AutoLevelUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&AutoLevelUpMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x007FD130_GUI_GUICharGenBase_RegisterHandler_CharGenAssignAttributeMessage.cpp
namespace GUI
{
}
namespace Registration
{
class GUICharGenBase : public GUI::GUIScene
{
  public:
    struct StaticClassInfo
    {
        static unsigned s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage &message);
    void RegisterHandler_CharGenAssignAttributeMessage();
};
} // namespace Registration

extern unsigned int DAT_00c1d264;
typedef Messages::Private::MemberFunctionMessageHandler<
    Registration::GUICharGenBase, CharGenAssignAttributeMessage,
    &Registration::GUICharGenBase::HandleMessage_CharGenAssignAttributeMessage>
    AttributeHandler;

template <> inline AttributeHandler::MemberFunctionMessageHandler()
{
    union {
        bool (Registration::GUICharGenBase::*method)(const CharGenAssignAttributeMessage &);
        void *address;
    } fn;
    fn.method = &Registration::GUICharGenBase::HandleMessage_CharGenAssignAttributeMessage;
    struct MemberPointer
    {
        void *address;
        int adjustment;
    } value;
    value.address = fn.address;
    value.adjustment = 0;
    *reinterpret_cast<MemberPointer *>(&handlerFn) = value;
}

// FUNCTION: 0x007FD130
void Registration::GUICharGenBase::RegisterHandler_CharGenAssignAttributeMessage()
{
    AttributeHandler *h = new AttributeHandler();
    if ((CharGenAssignAttributeMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAttributeMessage::GetType::s_guard = CharGenAssignAttributeMessage::GetType::s_guard | 1;
        if ((DAT_00c1d264 & 1) == 0)
        {
            DAT_00c1d264 = DAT_00c1d264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAttributeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGenBase::StaticClassInfo::s_guard & 1) == 0)
    {
        GUICharGenBase::StaticClassInfo::s_guard = GUICharGenBase::StaticClassInfo::s_guard | 1;
        GUICharGenBase::s_classInfo.parent =
            (Messages::ClassInfo *)static_cast<Messages::ClassInfo *(*)(...)>(&GUI::GUIScene::GetClassInfo)();
    }
    MessageRegistry *reg = (MessageRegistry *)this;
    reg->Register((unsigned int *)&GUICharGenBase::s_classInfo,
                  (unsigned int *)&CharGenAssignAttributeMessage::s_classInfo, (unsigned int)h);
}
