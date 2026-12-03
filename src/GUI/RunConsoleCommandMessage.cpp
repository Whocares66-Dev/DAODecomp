#include "GUI/RunConsoleCommandMessage.h"

Messages::ClassInfo GUI::RunConsoleCommandMessage::s_classInfo = {-1, 0};
unsigned int GUI::RunConsoleCommandMessage::GetType::s_guard;

namespace
{
class Archive
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void *p);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void *p);
    virtual void Serialize(void *p);
};
} // namespace

// From
// src/GUI/0x00525170_GUI_RunConsoleCommandMessage_RunConsoleCommandMessage.cpp
// FUNCTION: 0x00525170
GUI::RunConsoleCommandMessage::RunConsoleCommandMessage()
{
}

// From
// src/GUI/0x005251D0_GUI_RunConsoleCommandMessage_RunConsoleCommandMessage_constRunConsoleCommandMess.cpp
// FUNCTION: 0x005251D0
GUI::RunConsoleCommandMessage::RunConsoleCommandMessage(const RunConsoleCommandMessage &other)
    : GUI::GUIMessage(other), text(other.text)
{
}

// From
// src/GUI/0x00525240_GUI_RunConsoleCommandMessage_RunConsoleCommandMessage.cpp
// The original destructor omits the derived vftable store.
namespace GUI
{
class __declspec(novtable) RunConsoleCommandMessage;
}

// FUNCTION: 0x00525240
GUI::RunConsoleCommandMessage::~RunConsoleCommandMessage()
{
}

// From src/GUI/0x00525670_GUI_RunConsoleCommandMessage_CreateDefault.cpp
// FUNCTION: 0x00525670
void *GUI::RunConsoleCommandMessage::Create()
{
    return new RunConsoleCommandMessage();
}

// From src/GUI/0x00525AC0_GUI_RunConsoleCommandMessage_GetType.cpp
// FUNCTION: 0x00525AC0
void *GUI::RunConsoleCommandMessage::GetType()
{
    if ((GUI::RunConsoleCommandMessage::GetType::s_guard & 1) == 0)
    {
        GUI::RunConsoleCommandMessage::GetType::s_guard = GUI::RunConsoleCommandMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00525B00_GUI_RunConsoleCommandMessage_Clone.cpp
// FUNCTION: 0x00525B00
void *GUI::RunConsoleCommandMessage::Clone()
{
    return new RunConsoleCommandMessage(*this);
}

// From src/GUI/0x00525B70_GUI_RunConsoleCommandMessage_InitType.cpp
// FUNCTION: 0x00525B70
void GUI::RunConsoleCommandMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (GUIMessage::GetType::s_guard & 1) == 0)
    {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00525BD0_GUI_RunConsoleCommandMessage_Read.cpp
// FUNCTION: 0x00525BD0
void GUI::RunConsoleCommandMessage::Read(void *ar)
{
    ((Archive *)ar)->Serialize(&this->text);
}
