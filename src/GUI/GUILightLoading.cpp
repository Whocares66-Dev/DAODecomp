// The original translation unit of the object 0x007288E0..0x00728BC0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUILightLoading.h"

// From src/GUI/0x00728170_GUI_GUILightLoading_GUILightLoading.cpp

#include "GUI/GUIFadeToBlackLoading.h"
#include "FadeCompleteMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include <string.h>
#include "GUI/GUILoading.h"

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

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

} // namespace

// FUNCTION: 0x007288E0
SmartData::SmartObject *GUI::GUILightLoading::Clone()
{
    return new GUILightLoading(*this);
}

Messages::ClassInfo GUI::GUILightLoading::s_classInfo = {-1, 0};

// From src/GUI/0x00728530_GUI_GUILightLoading_RegisterClass.cpp
// The executable leaves the return value unspecified when the class is already
// registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
#pragma warning(pop)

// FUNCTION: 0x00728960
SmartData::SmartObject *GUI::GUIFadeToBlackLoading::Clone()
{
    return new GUIFadeToBlackLoading(*this);
}

// FUNCTION: 0x007289F0
GUI::GUILoading::GUILoading() : GUIScene(L"Loading", L"load_town", 8, 5, 0x10), GUILoading_data(LocString())
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUILoading", this);
    RegisterMember(this, L"LoadingText", &GUILoading_data);
}

Messages::ClassInfo GUI::GUILoading::s_classInfo = {-1, 0};

// the exe folds this body with GUI::GUIArmyControl::OnShow (0x0072B2A0)
void GUI::GUILoading::OnShow()
{
    GUIScene::OnShow();
}

// the exe folds this body with GUI::GUIDeath::Close (0x0072E250)
void GUI::GUILoading::Close()
{
    GUIScene::Close();
    GUILoading_data.Set(LocString());
}
