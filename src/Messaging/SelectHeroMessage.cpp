#include "PCH/GUIPCH.h"
#include "SelectHeroMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x0077C480_SelectHeroMessage_Clone.cpp
// FUNCTION: 0x0077C480
void *SelectHeroMessage::Clone()
{
    return new SelectHeroMessage(*this);
}

// From src/Messaging/0x0077C4F0_SelectHeroMessage_GetName.cpp
// FUNCTION: 0x0077C4F0
void *SelectHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectHeroMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectHeroMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectHeroMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectHeroMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectHeroMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SelectHeroMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&heroIndex);
}
