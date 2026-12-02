// The original translation unit of the object 0x007169D0..0x00716A50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "WStringMap.h"
#include "gfx/GFxPlayer.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIBookback.h"
#include "MessageRegistry.h"
#include "CClientExoApp.h"
#include "ScreenFade.h"
#include "IGUISystem.h"
#include "WorldMap.h"
#include "ShowBookContentsMessage.h"
#include "ShowBookFrontMessage.h"
#include "HideBookFrontMessage.h"
#include "HideBookBackMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/MessageFactoryRegistry.h"
#include "SmartData/TokenManager.h"

template <> void MessageFactoryRegistry::RegisterText<ShowBookContentsMessage>(const ECBase::ECString &);

template <> void MessageFactoryRegistry::RegisterText<ShowBookFrontMessage>(const ECBase::ECString &);

template <> void MessageFactoryRegistry::RegisterText<HideBookFrontMessage>(const ECBase::ECString &);

template <> void MessageFactoryRegistry::RegisterText<HideBookBackMessage>(const ECBase::ECString &);

template WStringMap<GPtr<GFxMovieDef> >::WStringMap(GPtr<GFxMovieDef>);

// From src/GUI/0x007169D0_GUI_GUIBookback_OnShow.cpp
// FUNCTION: 0x007169D0
void GUI::GUIBookback::OnShow()
{
    if (!shown)
    {
        GUIScene::OnShow();
        attr0C0.Set(false);
    }
}

// FUNCTION: 0x00716A00
void GUI::GUIBookback::SetShowBlack(bool show)
{
    attr0D0.Set(show);
}

// FUNCTION: 0x00716A20
void GUI::GUIBookback::SetShowContents(bool show)
{
    attr0C0.Set(show);
}

// FUNCTION: 0x00716A40
bool GUI::GUIBookback::HandleMessage_ShowBookContentsMessage(const ShowBookContentsMessage &)
{
    SetShowContents(true);
    return true;
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, HideBookBackMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    BookBackHandler;

template <> inline BookBackHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIBookback::*Callback)(const HideBookBackMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIBookback::HandleMessage_HideBookBackMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, ShowBookContentsMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    ShowBookContentsMessageHandler;

template <> inline ShowBookContentsMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIBookback::*Callback)(const ShowBookContentsMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIBookback::HandleMessage_ShowBookContentsMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, ShowBookFrontMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    ShowBookFrontMessageHandler;

template <> inline ShowBookFrontMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIBookback::*Callback)(const ShowBookFrontMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIBookback::HandleMessage_ShowBookFrontMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, HideBookFrontMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    HideBookFrontMessageHandler;

template <> inline HideBookFrontMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIBookback::*Callback)(const HideBookFrontMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIBookback::HandleMessage_HideBookFrontMessage;
}

#pragma warning(push)
#pragma warning(disable : 4716)
#pragma warning(pop)
