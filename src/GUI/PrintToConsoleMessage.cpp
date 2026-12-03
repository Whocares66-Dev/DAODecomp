// The original translation unit of the object 0x00525830..0x00525E30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Messages/DataStream.h"
#include "GUI/PrintToConsoleMessage.h"

Messages::ClassInfo GUI::PrintToConsoleMessage::s_classInfo = {-1, 0};

unsigned int GUI::PrintToConsoleMessage::GetType::s_guard;

extern ECBase::ECString g_emptyString;

#include "ECBase/ECString.h"
#include "GUI/PrintToLogMessage.h"

#include "GUI/RunConsoleCommandMessage.h"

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

#include "GUI/RunClientScriptMessage.h"

Messages::ClassInfo GUI::RunClientScriptMessage::s_classInfo = {-1, 0};

unsigned int GUI::RunClientScriptMessage::GetType::s_guard;

#include "GUI/RunScriptMessage.h"

Messages::ClassInfo GUI::RunScriptMessage::s_classInfo = {-1, 0};

unsigned int GUI::RunScriptMessage::GetType::s_guard;

// From src/GUI/0x00525830_GUI_PrintToConsoleMessage_GetType.cpp
// FUNCTION: 0x00525830
void *GUI::PrintToConsoleMessage::GetType()
{
    if ((GUI::PrintToConsoleMessage::GetType::s_guard & 1) == 0)
    {
        GUI::PrintToConsoleMessage::GetType::s_guard = GUI::PrintToConsoleMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00525870_GUI_PrintToConsoleMessage_Clone.cpp
// FUNCTION: 0x00525870
void *GUI::PrintToConsoleMessage::Clone()
{
    return new GUI::PrintToConsoleMessage(*this);
}

// From src/GUI/0x005258E0_GUI_PrintToConsoleMessage_InitType.cpp
// FUNCTION: 0x005258E0
void GUI::PrintToConsoleMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((GUIMessage::GetType::s_guard & 1) == 0))
    {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00525940_GUI_PrintToConsoleMessage_Read.cpp
// FUNCTION: 0x00525940
void GUI::PrintToConsoleMessage::Read(void *ar)
{
    ((Messages::DataStream *)ar)->ReadString(&this->text);
    ((Messages::DataStream *)ar)->ReadInt32(&this->kind);
    ((Messages::DataStream *)ar)->ReadFloat(&this->seconds);
}

// From src/GUI/0x00525980_GUI_PrintToLogMessage_GetType.cpp
// FUNCTION: 0x00525980
void *GUI::PrintToLogMessage::GetType()
{
    if ((GUI::PrintToLogMessage::GetType::s_guard & 1) == 0)
    {
        GUI::PrintToLogMessage::GetType::s_guard = GUI::PrintToLogMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x005259C0_GUI_PrintToLogMessage_Clone.cpp
// FUNCTION: 0x005259C0
void *GUI::PrintToLogMessage::Clone()
{
    return new PrintToLogMessage(*this);
}

// From src/GUI/0x00525A30_GUI_PrintToLogMessage_InitType.cpp
// FUNCTION: 0x00525A30
void GUI::PrintToLogMessage::InitType()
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

// From src/GUI/0x00525A90_GUI_PrintToLogMessage_Read.cpp
// FUNCTION: 0x00525A90
void GUI::PrintToLogMessage::Read(void *ar)
{
    ((Messages::DataStream *)ar)->ReadString(&this->PrintToLogMessage_data);
    ((Messages::DataStream *)ar)->ReadInt16(&this->level);
}

// From
// src/GUI/0x00525240_GUI_RunConsoleCommandMessage_RunConsoleCommandMessage.cpp
// The original destructor omits the derived vftable store.

namespace GUI
{
class __declspec(novtable) RunConsoleCommandMessage;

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

// From src/GUI/0x00525C10_GUI_RunClientScriptMessage_GetType.cpp
// FUNCTION: 0x00525C10
void *GUI::RunClientScriptMessage::GetType()
{
    if ((GUI::RunClientScriptMessage::GetType::s_guard & 1) == 0)
    {
        GUI::RunClientScriptMessage::GetType::s_guard = GUI::RunClientScriptMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00525C50_GUI_RunClientScriptMessage_Clone.cpp
// FUNCTION: 0x00525C50
void *GUI::RunClientScriptMessage::Clone()
{
    return new RunClientScriptMessage(*this);
}

// From src/GUI/0x00525CC0_GUI_RunClientScriptMessage_InitType.cpp
// FUNCTION: 0x00525CC0
void GUI::RunClientScriptMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/GUI/0x00525D20_GUI_RunScriptMessage_GetType.cpp
// FUNCTION: 0x00525D20
void *GUI::RunScriptMessage::GetType()
{
    if ((GUI::RunScriptMessage::GetType::s_guard & 1) == 0)
    {
        GUI::RunScriptMessage::GetType::s_guard = GUI::RunScriptMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00525D60_GUI_RunScriptMessage_Clone.cpp
// FUNCTION: 0x00525D60
void *GUI::RunScriptMessage::Clone()
{
    return new RunScriptMessage(*this);
}

// From src/GUI/0x00525DD0_GUI_RunScriptMessage_InitType.cpp
// FUNCTION: 0x00525DD0
void GUI::RunScriptMessage::InitType()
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
