// The original translation unit of the object 0x007281D0..0x00728710 (tools/tu_map.py), functions in exe order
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

#include "FadeCompleteMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo FadeCompleteMessage::s_classInfo = {-1, 0};

unsigned int FadeCompleteMessage::GetType::s_guard;

#include "GUI/GUILightLoading.h"

// From src/GUI/0x00728170_GUI_GUILightLoading_GUILightLoading.cpp

#include "GUI/GUIFadeToBlackLoading.h"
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

// The executable leaves EAX unspecified when the class is already registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
#pragma warning(pop)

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
int GUI::GUILightLoading::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            return SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x00728570
GUI::GUILoading::~GUILoading()
{
}

// From src/GUI/0x00728620_GUI_GUILoading_GetClassInfo.cpp
// FUNCTION: 0x00728620
Messages::ClassInfo *GUI::GUILoading::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00728650
int GUI::GUILoading::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            return SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x00728690
GUI::GUILoading::GUILoading(const GUILoading &other) : GUIScene(other), GUILoading_data(other.GUILoading_data)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void FadeCompleteMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FadeCompleteMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FadeCompleteMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void FadeCompleteMessage::vf20(int,int,int,int)
{}
