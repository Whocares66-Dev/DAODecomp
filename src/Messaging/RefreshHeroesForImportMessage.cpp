#include "PCH/GUIPCH.h"
#include "RefreshHeroesForImportMessage.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x0077C3A0_RefreshHeroesForImportMessage_Clone.cpp
// FUNCTION: 0x0077C3A0
void *RefreshHeroesForImportMessage::Clone()
{
    return new RefreshHeroesForImportMessage(*this);
}

// From src/Messaging/0x0077C410_RefreshHeroesForImportMessage_GetName.cpp
// FUNCTION: 0x0077C410
void *RefreshHeroesForImportMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshHeroesForImportMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshHeroesForImportMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshHeroesForImportMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshHeroesForImportMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RefreshHeroesForImportMessage::vf20(int, int, int, int)
{
}
