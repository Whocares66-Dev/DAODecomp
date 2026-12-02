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

// FUNCTION: 0x00728410
Messages::ClassInfo *GUI::GUIFadeToBlackLoading::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00728960
SmartData::SmartObject *GUI::GUIFadeToBlackLoading::Clone()
{
    return new GUIFadeToBlackLoading(*this);
}

// The executable leaves EAX unspecified when the class is already registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
#pragma warning(pop)
