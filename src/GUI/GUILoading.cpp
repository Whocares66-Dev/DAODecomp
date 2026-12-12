// The original translation unit of the object 0x007280B0..0x00729030 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUILightLoading.h"
#include "GUI/GUIFadeToBlackLoading.h"
#include "FadeCompleteMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include "GUI/GUICustomLoading.h"
#include "ECBase/ECString.h"
#include "GUI/GUILoading.h"

extern template SmartData::Attribute<ECBase::ECString>::~Attribute();
extern template SmartData::Attribute<TlkString>::~Attribute();
extern template SmartData::Attribute<TlkString>::Attribute(const SmartData::Attribute<TlkString> &);

Messages::ClassInfo FadeCompleteMessage::s_classInfo = {-1, 0};

Messages::ClassInfo GUI::GUIFadeToBlackLoading::s_classInfo = {-1, 0};

// FUNCTION: 0x007280B0
GUI::GUILightLoading::GUILightLoading() : GUIScene(L"LightLoading", L"load_light", 8, 1, 0x10)
{
}

// FUNCTION: 0x00728170
GUI::GUILightLoading::~GUILightLoading()
{
}

// FUNCTION: 0x00728190
GUI::GUIFadeToBlackLoading::~GUIFadeToBlackLoading()
{
}

// FUNCTION: 0x007281B0
bool GUI::GUIFadeToBlackLoading::HandleMessage(const FadeCompleteMessage &)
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

// FUNCTION: 0x007281D0
void GUI::GUICustomLoading::Close()
{
    GUIScene::Close();
    loadingImage.Set(L"");
}

// FUNCTION: 0x00728250 [thunk]:GUI::GUILightLoading::`vector deleting destructor'
// FUNCTION: 0x00728260 [thunk]:GUI::GUIFadeToBlackLoading::`vector deleting destructor'
// FUNCTION: 0x00728270 [thunk]:GUI::GUILightLoading::`vector deleting destructor'
// FUNCTION: 0x00728280 [thunk]:GUI::GUIFadeToBlackLoading::`vector deleting destructor'
// FUNCTION: 0x00728290 [thunk]:GUI::GUILightLoading::`vector deleting destructor'
// FUNCTION: 0x007282A0 [thunk]:GUI::GUIFadeToBlackLoading::`vector deleting destructor'

// From src/Messaging/0x007282B0_FadeCompleteMessage_GetType.cpp
// FUNCTION: 0x007282B0
Messages::ClassInfo *FadeCompleteMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007282F0_FadeCompleteMessage_InitType.cpp
// FUNCTION: 0x007282F0
void FadeCompleteMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x00728350_FadeCompleteMessage_GetName.cpp
// FUNCTION: 0x00728350
ECBase::ECString *FadeCompleteMessage::GetName()
{
    static ECBase::ECString s_name(L"FadeCompleteMessage");
    return &s_name;
}

// From src/GUI/0x007283C0_GUI_GUILightLoading_GetClassInfo.cpp
// FUNCTION: 0x007283C0
Messages::ClassInfo *GUI::GUILightLoading::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x007283F0 GUI::GUILightLoading::`scalar deleting destructor'

// FUNCTION: 0x00728410
Messages::ClassInfo *GUI::GUIFadeToBlackLoading::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00728440 GUI::GUIFadeToBlackLoading::`scalar deleting destructor'

// From src/Messaging/0x00728460_FadeCompleteMessage_Create.cpp
// FUNCTION: 0x00728460
Messages::Message *FadeCompleteMessage::Create()
{
    return new FadeCompleteMessage();
}

// From src/Messaging/0x007284C0_FadeCompleteMessage_Clone.cpp
// FUNCTION: 0x007284C0
Messages::Message *FadeCompleteMessage::Clone()
{
    return new FadeCompleteMessage(*this);
}

// FUNCTION: 0x00728530
void GUI::GUILightLoading::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x00728570
GUI::GUILoading::~GUILoading()
{
}

// FUNCTION: 0x007285F0 [thunk]:GUI::GUILoading::`vector deleting destructor'
// FUNCTION: 0x00728600 [thunk]:GUI::GUILoading::`vector deleting destructor'
// FUNCTION: 0x00728610 [thunk]:GUI::GUILoading::`vector deleting destructor'

// From src/GUI/0x00728620_GUI_GUILoading_GetClassInfo.cpp
// FUNCTION: 0x00728620 GUI::GUILoading::GetClassInfo

// FUNCTION: 0x00728650 GUI::GUILoading::RegisterClass

// FUNCTION: 0x00728690
GUI::GUILoading::GUILoading(const GUILoading &other) : GUIScene(other), loadingText(other.loadingText)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void FadeCompleteMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FadeCompleteMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FadeCompleteMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void FadeCompleteMessage::vf20(int, int, int, int)
{
}

// FUNCTION: 0x00728710
GUI::GUICustomLoading::~GUICustomLoading()
{
}

// FUNCTION: 0x00728790 [thunk]:GUI::GUICustomLoading::`vector deleting destructor'
// FUNCTION: 0x007287A0 [thunk]:GUI::GUICustomLoading::`vector deleting destructor'
// FUNCTION: 0x007287B0 [thunk]:GUI::GUICustomLoading::`vector deleting destructor'

// FUNCTION: 0x007287C0 MessageRegistry::RegisterHandler<GUI::GUIFadeToBlackLoading,FadeCompleteMessage,{GUI::GUIFadeToBlackLoading::HandleMessage,0}>

// FUNCTION: 0x00728850
SmartData::SmartObject *GUI::GUILoading::Clone()
{
    return new GUILoading(*this);
}

// FUNCTION: 0x007288C0 GUI::GUILoading::`scalar deleting destructor'

// FUNCTION: 0x007288E0
SmartData::SmartObject *GUI::GUILightLoading::Clone()
{
    return new GUILightLoading(*this);
}

Messages::ClassInfo GUI::GUILightLoading::s_classInfo = {-1, 0};

// FUNCTION: 0x00728960
SmartData::SmartObject *GUI::GUIFadeToBlackLoading::Clone()
{
    return new GUIFadeToBlackLoading(*this);
}

// FUNCTION: 0x007289F0
GUI::GUILoading::GUILoading() : GUIScene(L"Loading", L"load_town", 8, 5, 0x10), loadingText(LocString())
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUILoading", this);
    RegisterNamedMember(this, L"LoadingText", &loadingText);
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
    loadingText.Set(LocString());
}

// FUNCTION: 0x00728BC0
GUI::GUICustomLoading::GUICustomLoading()
    : GUIScene(L"CustomLoading", L"load_custom", 8, 1, 0x10), loadingImage(ECBase::ECString())
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUICustomLoading", this);
    RegisterNamedMember(this, L"LoadingImage", &loadingImage);
}

// FUNCTION: 0x00728D90 GUI::GUICustomLoading::`scalar deleting destructor'

// FUNCTION: 0x00728DB0
void GUI::GUIFadeToBlackLoading::RegisterMessageHandlers()
{
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUIFadeToBlackLoading, FadeCompleteMessage,
                          &GUI::GUIFadeToBlackLoading::HandleMessage>();
}

// FUNCTION: 0x00728DC0
void GUI::GUIFadeToBlackLoading::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIFadeToBlackLoading::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00728E10 MessageFactoryRegistry::RegisterText<FadeCompleteMessage>

// FUNCTION: 0x00728ED0
GUI::GUIFadeToBlackLoading::GUIFadeToBlackLoading() : GUIScene(L"FadeToBlackLoading", L"load_fade", 8, 0, 0)
{
    behaviourMask += 4;
    fadeComplete = false;
    SmartData::TokenManager::Get()->RegisterToken(L"GUIFadeToBlackLoading", this);
    MessageFactoryRegistry::Get()->RegisterText<FadeCompleteMessage>(L"FadeCompleteMessage");
}

// FUNCTION: 0x00AD77C0 `FadeCompleteMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
