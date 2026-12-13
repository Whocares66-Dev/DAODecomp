// The original translation unit of the object 0x007169D0..0x00717BA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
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

Messages::ClassInfo GUI::GUIBookback::s_classInfo = {-1, 0};

Messages::ClassInfo ShowBookContentsMessage::s_classInfo = {-1, 0};

Messages::ClassInfo ShowBookFrontMessage::s_classInfo = {-1, 0};

Messages::ClassInfo HideBookFrontMessage::s_classInfo = {-1, 0};

Messages::ClassInfo HideBookBackMessage::s_classInfo = {-1, 0};

// From src/GUI/0x007169D0_GUI_GUIBookback_OnShow.cpp
// FUNCTION: 0x007169D0
void GUI::GUIBookback::OnShow()
{
    if (!shown)
    {
        GUIScene::OnShow();
        showContents.Set(false);
    }
}

// FUNCTION: 0x00716A00
void GUI::GUIBookback::SetShowBlack(bool show)
{
    showBlack.Set(show);
}

// FUNCTION: 0x00716A20
void GUI::GUIBookback::SetShowContents(bool show)
{
    showContents.Set(show);
}

// FUNCTION: 0x00716A40
bool GUI::GUIBookback::HandleMessage(const ShowBookContentsMessage &)
{
    SetShowContents(true);
    return true;
}

// From src/Messaging/0x00716A50_ShowBookContentsMessage_Create.cpp
// FUNCTION: 0x00716A50
Messages::Message *ShowBookContentsMessage::Create()
{
    return new ShowBookContentsMessage();
}

// From src/Messaging/0x00716AB0_ShowBookFrontMessage_Create.cpp
// FUNCTION: 0x00716AB0
Messages::Message *ShowBookFrontMessage::Create()
{
    return new ShowBookFrontMessage();
}

// From src/Messaging/0x00716B10_HideBookFrontMessage_Create.cpp
// FUNCTION: 0x00716B10
Messages::Message *HideBookFrontMessage::Create()
{
    return new HideBookFrontMessage();
}

// From src/Messaging/0x00716B70_HideBookBackMessage_Create.cpp
// FUNCTION: 0x00716B70
Messages::Message *HideBookBackMessage::Create()
{
    return new HideBookBackMessage();
}

// From src/Messaging/0x00716BD0_ShowBookContentsMessage_GetType.cpp
// FUNCTION: 0x00716BD0
Messages::ClassInfo *ShowBookContentsMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00716C00_ShowBookContentsMessage_Clone.cpp
// FUNCTION: 0x00716C00
Messages::Message *ShowBookContentsMessage::Clone()
{
    return new ShowBookContentsMessage(*this);
}

// From src/Messaging/0x00716C70_ShowBookContentsMessage_InitType.cpp
// FUNCTION: 0x00716C70
void ShowBookContentsMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x00716C90_ShowBookContentsMessage_GetName.cpp
// FUNCTION: 0x00716C90
ECBase::ECString *ShowBookContentsMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowBookContentsMessage");
    return &s_name;
}

// From src/Messaging/0x00716D00_ShowBookFrontMessage_GetType.cpp
// FUNCTION: 0x00716D00
Messages::ClassInfo *ShowBookFrontMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00716D30_ShowBookFrontMessage_Clone.cpp
// FUNCTION: 0x00716D30
Messages::Message *ShowBookFrontMessage::Clone()
{
    return new ShowBookFrontMessage(*this);
}

// From src/Messaging/0x00716DA0_ShowBookFrontMessage_InitType.cpp
// FUNCTION: 0x00716DA0
void ShowBookFrontMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x00716DC0_ShowBookFrontMessage_GetName.cpp
// FUNCTION: 0x00716DC0
ECBase::ECString *ShowBookFrontMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowBookFrontMessage");
    return &s_name;
}

// From src/Messaging/0x00716E30_HideBookFrontMessage_GetType.cpp
// FUNCTION: 0x00716E30
Messages::ClassInfo *HideBookFrontMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00716E60_HideBookFrontMessage_Clone.cpp
// FUNCTION: 0x00716E60
Messages::Message *HideBookFrontMessage::Clone()
{
    return new HideBookFrontMessage(*this);
}

// From src/Messaging/0x00716ED0_HideBookFrontMessage_InitType.cpp
// FUNCTION: 0x00716ED0
void HideBookFrontMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x00716EF0_HideBookFrontMessage_GetName.cpp
// FUNCTION: 0x00716EF0
ECBase::ECString *HideBookFrontMessage::GetName()
{
    static ECBase::ECString s_name(L"HideBookFrontMessage");
    return &s_name;
}

// From src/Messaging/0x00716F60_HideBookBackMessage_GetType.cpp
// FUNCTION: 0x00716F60
Messages::ClassInfo *HideBookBackMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00716F90_HideBookBackMessage_Clone.cpp
// FUNCTION: 0x00716F90
Messages::Message *HideBookBackMessage::Clone()
{
    return new HideBookBackMessage(*this);
}

// From src/Messaging/0x00717000_HideBookBackMessage_InitType.cpp
// FUNCTION: 0x00717000
void HideBookBackMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x00717020_HideBookBackMessage_GetName.cpp
// FUNCTION: 0x00717020
ECBase::ECString *HideBookBackMessage::GetName()
{
    static ECBase::ECString s_name(L"HideBookBackMessage");
    return &s_name;
}

// FUNCTION: 0x00717090
void GUI::GUIBookback::Close()
{
    GUIScene::Close();
    g_clientExoApp->screenFade->SetBlurState(2);
    showContents.Set(false);
}

// FUNCTION: 0x007170C0
bool GUI::GUIBookback::HandleMessage(const ShowBookFrontMessage &)
{
    WorldMap *worldMap = g_clientExoApp->GetWorldMap();
    if (worldMap && worldMap->GetTravelState() == 2)
    {
        return true;
    }
    g_clientExoApp->guiSystem->ShowScene(0x3c);
    return true;
}

// FUNCTION: 0x00717100
bool GUI::GUIBookback::HandleMessage(const HideBookFrontMessage &)
{
    g_clientExoApp->guiSystem->CloseScene(0x3c);
    return true;
}

// FUNCTION: 0x00717120
bool GUI::GUIBookback::HandleMessage(const HideBookBackMessage &)
{
    if (!g_clientExoApp->guiSystem->GetShowBookBack())
        g_clientExoApp->guiSystem->CloseScene(SceneId);
    return true;
}

// FUNCTION: 0x00717150
GUI::GUIBookback::~GUIBookback()
{
}

// FUNCTION: 0x007171E0 [thunk]:GUI::GUIBookback::`vector deleting destructor'

// FUNCTION: 0x007171F0 [thunk]:GUI::GUIBookback::`vector deleting destructor'

// FUNCTION: 0x00717200 [thunk]:GUI::GUIBookback::`vector deleting destructor'

// FUNCTION: 0x00717210
Messages::ClassInfo *GUI::GUIBookback::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00717240
GUI::GUIBookback::GUIBookback(const GUIBookback &other)
    : GUI::GUIScene(other), showContents(other.showContents), showBlack(other.showBlack)
{
}

// FUNCTION: 0x007172A0 MessageRegistry::RegisterHandler<GUI::GUIBookback,ShowBookContentsMessage,{GUI::GUIBookback::HandleMessage,0}>

// FUNCTION: 0x00717320 MessageRegistry::RegisterHandler<GUI::GUIBookback,ShowBookFrontMessage,{GUI::GUIBookback::HandleMessage,0}>

// FUNCTION: 0x007173A0 MessageRegistry::RegisterHandler<GUI::GUIBookback,HideBookFrontMessage,{GUI::GUIBookback::HandleMessage,0}>

// FUNCTION: 0x00717420 MessageRegistry::RegisterHandler<GUI::GUIBookback,HideBookBackMessage,{GUI::GUIBookback::HandleMessage,0}>

// FUNCTION: 0x007174A0
SmartData::SmartObject *GUI::GUIBookback::Clone()
{
    return new GUIBookback(*this);
}

// FUNCTION: 0x00717510 GUI::GUIBookback::`scalar deleting destructor'

// FUNCTION: 0x00717530
void GUI::GUIBookback::RegisterMessageHandlers()
{
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUIBookback, ShowBookContentsMessage, &GUI::GUIBookback::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUIBookback, ShowBookFrontMessage, &GUI::GUIBookback::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUIBookback, HideBookFrontMessage, &GUI::GUIBookback::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUIBookback, HideBookBackMessage, &GUI::GUIBookback::HandleMessage>();
}

// FUNCTION: 0x00717560
void GUI::GUIBookback::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIBookback::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x007175B0 MessageFactoryRegistry::RegisterText<ShowBookContentsMessage>

// FUNCTION: 0x00717670 MessageFactoryRegistry::RegisterText<ShowBookFrontMessage>

// FUNCTION: 0x00717730 MessageFactoryRegistry::RegisterText<HideBookFrontMessage>

// FUNCTION: 0x007177F0 MessageFactoryRegistry::RegisterText<HideBookBackMessage>

// FUNCTION: 0x007178B0
GUI::GUIBookback::GUIBookback() : GUIScene(L"BookBack", L"BookBack", 2, 0, 0), showContents(false), showBlack(false)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIBookback", this);
    AddNamedMember(L"ShowContents", &showContents);
    AddNamedMember(L"ShowBlack", &showBlack);
    MessageFactoryRegistry::Get()->RegisterText<ShowBookContentsMessage>(L"ShowBookContentsMessage");
    MessageFactoryRegistry::Get()->RegisterText<ShowBookFrontMessage>(L"ShowBookFrontMessage");
    MessageFactoryRegistry::Get()->RegisterText<HideBookFrontMessage>(L"HideBookFrontMessage");
    MessageFactoryRegistry::Get()->RegisterText<HideBookBackMessage>(L"HideBookBackMessage");
}

// FUNCTION: 0x00AD75D0 `ShowBookContentsMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD75E0 `ShowBookFrontMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD75F0 `HideBookFrontMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD7600 `HideBookBackMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
