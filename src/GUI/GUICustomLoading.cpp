// The original translation unit of the object 0x00728710..0x007288E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUICustomLoading.h"
#include "SmartData/TokenManager.h"

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

} // namespace

#include "GUI/GUIFadeToBlackLoading.h"
#include "FadeCompleteMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include <string.h>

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

#include "GUI/GUILoading.h"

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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&FadeCompleteMessage::s_classInfo), reinterpret_cast<unsigned int>(handler));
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
