#include "PCH/GUIPCH.h"
#include "GUI/TestSoundSetMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::TestSoundSetMessage::s_classInfo = {-1, 0};
unsigned int GUI::TestSoundSetMessage::GetType::s_guard;

// From src/GUI/0x00607DA0_GUI_TestSoundSetMessage_CreateDefault.cpp
// FUNCTION: 0x00607DA0
void *GUI::TestSoundSetMessage::Create()
{
    return new TestSoundSetMessage();
}

// From src/GUI/0x00609F70_GUI_TestSoundSetMessage_GetType.cpp
// FUNCTION: 0x00609F70
void *GUI::TestSoundSetMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609FA0_GUI_TestSoundSetMessage_Clone.cpp
// FUNCTION: 0x00609FA0
void *GUI::TestSoundSetMessage::Clone()
{
    return new TestSoundSetMessage(*this);
}

// From src/GUI/0x0060A010_GUI_TestSoundSetMessage_InitType.cpp
// FUNCTION: 0x0060A010
void GUI::TestSoundSetMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x0060A030_GUI_TestSoundSetMessage_GetName.cpp
// FUNCTION: 0x0060A030
void *GUI::TestSoundSetMessage::GetName()
{
    static ECBase::ECString s_name(L"TestSoundSetMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void GUI::TestSoundSetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&soundSetId);
}
