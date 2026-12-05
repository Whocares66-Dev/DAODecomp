// The original translation unit of the object 0x007280B0..0x007281D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUILightLoading.h"
#include "GUI/GUIFadeToBlackLoading.h"
#include "FadeCompleteMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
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

// FUNCTION: 0x007280B0
GUI::GUILightLoading::GUILightLoading() : GUIScene(L"LightLoading", L"load_light", 8, 1, 0x10)
{
}

// From src/GUI/0x00728170_GUI_GUILightLoading_GUILightLoading.cpp

// FUNCTION: 0x00728170
GUI::GUILightLoading::~GUILightLoading()
{
}

// From src/GUI/0x00728530_GUI_GUILightLoading_RegisterClass.cpp
// The executable leaves the return value unspecified when the class is already
// registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
#pragma warning(pop)

// FUNCTION: 0x00728190
GUI::GUIFadeToBlackLoading::~GUIFadeToBlackLoading()
{
}

// FUNCTION: 0x007281B0
bool GUI::GUIFadeToBlackLoading::HandleMessage_FadeCompleteMessage(const FadeCompleteMessage &)
{
    fadeComplete = true;
    return true;
}

// FUNCTION: 0x007281C0
void GUI::GUIFadeToBlackLoading::OnShow()
{
    fadeComplete = false;
    GUIScene::OnShow();
}
