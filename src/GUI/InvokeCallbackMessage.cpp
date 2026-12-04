// The original translation unit of the object 0x00607FF0..0x00608320 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/ForceInventoryRefreshMessage.h"
#include "ECBase/ECString.h"
#include "GUI/InvokeCallbackMessage.h"

namespace Messages
{
extern int s_classInfo[1];

}

struct ClassInfoStub
{
    void *parent;
};

class Archive
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void *p);
};

// From src/GUI/0x00607FF0_GUI_ForceInventoryRefreshMessage_CreateDefault.cpp
// FUNCTION: 0x00607FF0
void *GUI::ForceInventoryRefreshMessage::Create()
{
    return new GUI::ForceInventoryRefreshMessage();
}

// From src/GUI/0x00608050_GUI_InvokeCallbackMessage_InvokeCallbackMessage.cpp
// FUNCTION: 0x00608050
GUI::InvokeCallbackMessage::InvokeCallbackMessage()
{
}

// From src/GUI/0x006080C0_GUI_InvokeCallbackMessage_GetType.cpp
// FUNCTION: 0x006080C0
void *GUI::InvokeCallbackMessage::GetType()
{
    if ((GUI::InvokeCallbackMessage::GetType::s_guard & 1) == 0)
    {
        GUI::InvokeCallbackMessage::GetType::s_guard = GUI::InvokeCallbackMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608100_GUI_InvokeCallbackMessage_InitType.cpp
// FUNCTION: 0x00608100
void GUI::InvokeCallbackMessage::InitType()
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

// From src/GUI/0x00608160_GUI_InvokeCallbackMessage_Read.cpp
// FUNCTION: 0x00608160
void GUI::InvokeCallbackMessage::Read(void *ar)
{
    ((Archive *)ar)->Slot5(&this->movieName);
    ((Archive *)ar)->Slot5(&this->functionName);
    ((Archive *)ar)->Slot5(&this->argument);
}

// From src/GUI/0x006081A0_GUI_InvokeCallbackMessage_GetName.cpp
// FUNCTION: 0x006081A0
void *GUI::InvokeCallbackMessage::GetName()
{
    static ECBase::ECString s_name(L"InvokeCallbackMessage");
    return &s_name;
}

// From src/GUI/0x00608210_GUI_InvokeCallbackMessage_InvokeCallbackMessage.cpp
// FUNCTION: 0x00608210
GUI::InvokeCallbackMessage::InvokeCallbackMessage(const InvokeCallbackMessage &other)
    : Messages::GameMessage(other), movieName(other.movieName), functionName(other.functionName),
      argument(other.argument)
{
}

// The original destructor omits the derived vftable store.

namespace GUI
{
class __declspec(novtable) InvokeCallbackMessage;

}

// From src/GUI/0x006082A0_GUI_InvokeCallbackMessage_InvokeCallbackMessage.cpp
// FUNCTION: 0x006082A0
GUI::InvokeCallbackMessage::~InvokeCallbackMessage()
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUI::InvokeCallbackMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GUI::InvokeCallbackMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUI::InvokeCallbackMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUI::InvokeCallbackMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUI::InvokeCallbackMessage::vf20(int, int, int, int)
{
}
