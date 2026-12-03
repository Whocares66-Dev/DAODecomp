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
