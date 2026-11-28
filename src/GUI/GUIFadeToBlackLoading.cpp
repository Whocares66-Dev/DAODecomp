#include "GUI/GUIFadeToBlackLoading.h"

#include "FadeCompleteMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include <string.h>

Messages::ClassInfo GUI::GUIFadeToBlackLoading::s_classInfo = {-1, 0};

inline Messages::Private::MessageHandler::MessageHandler()
{
}

namespace Messages
{
namespace Private
{
// Use the specialization emitted by MemberFunctionMessageHandler.cpp.
typedef MemberFunctionMessageHandler<GUI::GUIFadeToBlackLoading, FadeCompleteMessage,
                                     &GUI::GUIFadeToBlackLoading::HandleMessage>
    FadeHandler;

template <> inline FadeHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIFadeToBlackLoading::*Callback)(const FadeCompleteMessage &);
    Callback callback = &GUI::GUIFadeToBlackLoading::HandleMessage_FadeCompleteMessage;
    memcpy(&handlerFn, &callback, sizeof(callback));
}
} // namespace Private
} // namespace Messages

// FUNCTION: 0x00728190
GUI::GUIFadeToBlackLoading::~GUIFadeToBlackLoading()
{
}

// FUNCTION: 0x007281B0
bool GUI::GUIFadeToBlackLoading::HandleMessage_FadeCompleteMessage(const FadeCompleteMessage &)
{
    unkC0 = true;
    return true;
}

// FUNCTION: 0x007281C0
void GUI::GUIFadeToBlackLoading::OnShow()
{
    unkC0 = false;
    GUIScene::OnShow();
}

// FUNCTION: 0x00728410
Messages::ClassInfo *GUI::GUIFadeToBlackLoading::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x007287C0
void GUI::GUIFadeToBlackLoading::RegisterHandler_FadeCompleteMessage()
{
    Messages::Private::FadeHandler *handler = new Messages::Private::FadeHandler;
    if ((FadeCompleteMessage::GetType::s_guard & 1) == 0)
    {
        FadeCompleteMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        FadeCompleteMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&FadeCompleteMessage::s_classInfo), reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x00728960
SmartData::SmartObject *GUI::GUIFadeToBlackLoading::Clone()
{
    return new GUIFadeToBlackLoading(*this);
}

// FUNCTION: 0x00728DB0
void GUI::GUIFadeToBlackLoading::RegisterMessageHandlers()
{
    GUIFadeToBlackLoading *self = reinterpret_cast<GUIFadeToBlackLoading *>(MessageRegistry::Get());
    self->RegisterHandler_FadeCompleteMessage();
}

// The executable leaves EAX unspecified when the class is already registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
// FUNCTION: 0x00728DC0
int GUI::GUIFadeToBlackLoading::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIFadeToBlackLoading::RegisterMessageHandlers();
    }
}
#pragma warning(pop)

// FUNCTION: 0x00728ED0
GUI::GUIFadeToBlackLoading::GUIFadeToBlackLoading() : GUIScene(L"FadeToBlackLoading", L"load_fade", 8, 0, 0)
{
    behaviourMask += 4;
    unkC0 = false;
    SmartData::TokenManager::Get()->RegisterToken(L"GUIFadeToBlackLoading", this);
    MessageFactoryRegistry::Get()->RegisterText<FadeCompleteMessage>(L"FadeCompleteMessage");
}
