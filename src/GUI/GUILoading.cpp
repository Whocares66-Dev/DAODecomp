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
#include <string.h>

inline Messages::Private::MessageHandler::MessageHandler()
{
}

#include "GUI/GUICustomLoading.h"
#include "ECBase/ECString.h"
#include "GUI/GUILoading.h"

template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();
template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();
template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::
    Attribute(const SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> &);

Messages::ClassInfo FadeCompleteMessage::s_classInfo = {-1, 0};

unsigned int FadeCompleteMessage::GetType::s_guard;

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

} // namespace

Messages::ClassInfo GUI::GUIFadeToBlackLoading::s_classInfo = {-1, 0};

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

namespace Messages
{
namespace Private
{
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
    GUICustomLoading_data.Set(L"");
}

// From src/Messaging/0x007282B0_FadeCompleteMessage_GetType.cpp
// FUNCTION: 0x007282B0
void *FadeCompleteMessage::GetType()
{
    if ((FadeCompleteMessage::GetType::s_guard & 1) == 0)
    {
        FadeCompleteMessage::GetType::s_guard = FadeCompleteMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007282F0_FadeCompleteMessage_InitType.cpp
// FUNCTION: 0x007282F0
void FadeCompleteMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00728350_FadeCompleteMessage_GetName.cpp
// FUNCTION: 0x00728350
void *FadeCompleteMessage::GetName()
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

// FUNCTION: 0x00728410
Messages::ClassInfo *GUI::GUIFadeToBlackLoading::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/Messaging/0x00728460_FadeCompleteMessage_Create.cpp
// FUNCTION: 0x00728460
void *FadeCompleteMessage::Create()
{
    return new FadeCompleteMessage();
}

// From src/Messaging/0x007284C0_FadeCompleteMessage_Clone.cpp
// FUNCTION: 0x007284C0
void *FadeCompleteMessage::Clone()
{
    return new FadeCompleteMessage(*this);
}

// FUNCTION: 0x00728530
void GUI::GUILightLoading::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x00728570
GUI::GUILoading::~GUILoading()
{
}

// From src/GUI/0x00728620_GUI_GUILoading_GetClassInfo.cpp
// FUNCTION: 0x00728620 GUI::GUILoading::GetClassInfo

// FUNCTION: 0x00728650 GUI::GUILoading::RegisterClass

// FUNCTION: 0x00728690
GUI::GUILoading::GUILoading(const GUILoading &other) : GUIScene(other), GUILoading_data(other.GUILoading_data)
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

// FUNCTION: 0x00728850
SmartData::SmartObject *GUI::GUILoading::Clone()
{
    return new GUILoading(*this);
}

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

// FUNCTION: 0x00728E10 MessageFactoryRegistry::RegisterText<FadeCompleteMessage>

// FUNCTION: 0x00728ED0
GUI::GUIFadeToBlackLoading::GUIFadeToBlackLoading() : GUIScene(L"FadeToBlackLoading", L"load_fade", 8, 0, 0)
{
    behaviourMask += 4;
    fadeComplete = false;
    SmartData::TokenManager::Get()->RegisterToken(L"GUIFadeToBlackLoading", this);
    MessageFactoryRegistry::Get()->RegisterText<FadeCompleteMessage>(L"FadeCompleteMessage");
}
