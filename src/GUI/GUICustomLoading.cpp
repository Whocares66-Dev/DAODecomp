// The original translation unit of the object 0x00728710..0x00729030 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUICustomLoading.h"
#include "SmartData/TokenManager.h"
#include "GUI/GUIFadeToBlackLoading.h"
#include "FadeCompleteMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include <string.h>
#include "GUI/GUILoading.h"

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

} // namespace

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

// FUNCTION: 0x00728710
GUI::GUICustomLoading::~GUICustomLoading()
{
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
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &FadeCompleteMessage::s_classInfo, handler);
}

// The executable leaves EAX unspecified when the class is already registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
#pragma warning(pop)

// From src/GUI/0x00728690_GUI_GUILoading_GUILoading_constGUILoading.cpp

// FUNCTION: 0x00728850
SmartData::SmartObject *GUI::GUILoading::Clone()
{
    return new GUILoading(*this);
}

// FUNCTION: 0x00728BC0
GUI::GUICustomLoading::GUICustomLoading()
    : GUIScene(L"CustomLoading", L"load_custom", 8, 1, 0x10), GUICustomLoading_data(ECBase::ECString())
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUICustomLoading", this);
    RegisterMember(this, L"LoadingImage", &GUICustomLoading_data);
}

// FUNCTION: 0x00728DB0
void GUI::GUIFadeToBlackLoading::RegisterMessageHandlers()
{
    GUIFadeToBlackLoading *self = reinterpret_cast<GUIFadeToBlackLoading *>(MessageRegistry::Get());
    self->RegisterHandler_FadeCompleteMessage();
}

// The executable leaves EAX unspecified when the class is already registered.

// FUNCTION: 0x00728DC0
void GUI::GUIFadeToBlackLoading::RegisterClass()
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

// FUNCTION: 0x00728ED0
GUI::GUIFadeToBlackLoading::GUIFadeToBlackLoading() : GUIScene(L"FadeToBlackLoading", L"load_fade", 8, 0, 0)
{
    behaviourMask += 4;
    fadeComplete = false;
    SmartData::TokenManager::Get()->RegisterToken(L"GUIFadeToBlackLoading", this);
    MessageFactoryRegistry::Get()->RegisterText<FadeCompleteMessage>(L"FadeCompleteMessage");
}
