// The original translation unit of the object 0x00773330..0x00773450 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "RefreshHeroesMessage.h"
#include "ECBase/ECString.h"

#include "RefreshHeroesForImportMessage.h"

#include "SelectHeroMessage.h"

// From src/Messaging/0x00773330_RefreshHeroesMessage_InitType.cpp
// FUNCTION: 0x00773330
void RefreshHeroesMessage::InitType()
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
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00773390_RefreshHeroesForImportMessage_InitType.cpp
// FUNCTION: 0x00773390
void RefreshHeroesForImportMessage::InitType()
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
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007733F0_SelectHeroMessage_InitType.cpp
// FUNCTION: 0x007733F0
void SelectHeroMessage::InitType()
{
    if ((SelectHeroMessage::GetType::s_guard & 1) == 0)
    {
        SelectHeroMessage::GetType::s_guard = SelectHeroMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshHeroesMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshHeroesMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshHeroesMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshHeroesMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RefreshHeroesMessage::vf20(int, int, int, int)
{
}

// FUNCTION: 0x0077C2C0
void *RefreshHeroesMessage::Clone()
{
    return new RefreshHeroesMessage(*this);
}

// FUNCTION: 0x0077C330
void *RefreshHeroesMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshHeroesMessage");
    return &s_name;
}
