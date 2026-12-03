#include "ShowAllGuiLabelsMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowAllGuiLabelsMessage::s_classInfo = {-1, 0};
unsigned int ShowAllGuiLabelsMessage::GetType::s_guard;

// From src/Messaging/0x00775AF0_ShowAllGuiLabelsMessage_GetType.cpp
// FUNCTION: 0x00775AF0
void *ShowAllGuiLabelsMessage::GetType()
{
    if ((ShowAllGuiLabelsMessage::GetType::s_guard & 1) == 0)
    {
        ShowAllGuiLabelsMessage::GetType::s_guard = ShowAllGuiLabelsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775B30_ShowAllGuiLabelsMessage_InitType.cpp
// FUNCTION: 0x00775B30
void ShowAllGuiLabelsMessage::InitType()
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

// From src/Messaging/0x007795A0_ShowAllGuiLabelsMessage_Create.cpp
// FUNCTION: 0x007795A0
void *ShowAllGuiLabelsMessage::Create()
{
    return new ShowAllGuiLabelsMessage();
}

// From src/Messaging/0x0077FB00_ShowAllGuiLabelsMessage_Clone.cpp
// FUNCTION: 0x0077FB00
void *ShowAllGuiLabelsMessage::Clone()
{
    return new ShowAllGuiLabelsMessage(*this);
}

// From src/Messaging/0x0077FB70_ShowAllGuiLabelsMessage_GetName.cpp
// FUNCTION: 0x0077FB70
void *ShowAllGuiLabelsMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowAllGuiLabelsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowAllGuiLabelsMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAllGuiLabelsMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAllGuiLabelsMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowAllGuiLabelsMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void ShowAllGuiLabelsMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&showLabels);
}
