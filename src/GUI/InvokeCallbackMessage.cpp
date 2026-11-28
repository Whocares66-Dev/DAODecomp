#include "GUI/InvokeCallbackMessage.h"

extern unsigned int DAT_00c1d264;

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

// From src/GUI/0x00608050_GUI_InvokeCallbackMessage_InvokeCallbackMessage.cpp
// FUNCTION: 0x00608050
GUI::InvokeCallbackMessage::InvokeCallbackMessage()
{
}

// From src/GUI/0x006080C0_GUI_InvokeCallbackMessage_GetType.cpp
// FUNCTION: 0x006080C0
void *GUI::InvokeCallbackMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((DAT_00c1d264 & 1) == 0)
        {
            DAT_00c1d264 = DAT_00c1d264 | 1;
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
    ((Archive *)ar)->Slot5(&this->name4);
    ((Archive *)ar)->Slot5(&this->name20);
    ((Archive *)ar)->Slot5(&this->name3C);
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
    : Messages::GameMessage(other), name4(other.name4), name20(other.name20), name3C(other.name3C)
{
}

// From src/GUI/0x0060C380_GUI_InvokeCallbackMessage_Create.cpp
// FUNCTION: 0x0060C380
void *GUI::InvokeCallbackMessage::Create()
{
    InvokeCallbackMessage *p = new InvokeCallbackMessage();
    return p;
}

// From src/GUI/0x0060C4A0_GUI_InvokeCallbackMessage_Clone.cpp
// FUNCTION: 0x0060C4A0
void *GUI::InvokeCallbackMessage::Clone()
{
    return new InvokeCallbackMessage(*this);
}

// From src/GUI/0x00652570_GUI_InvokeCallbackMessage_InvokeCallbackMessage.cpp
// FUNCTION: 0x00652570
GUI::InvokeCallbackMessage::InvokeCallbackMessage(const ECBase::ECString &movie, const ECBase::ECString &function,
                                                  const ECBase::ECString &argument)
    : Messages::GameMessage(), name4(movie), name20(function), name3C(argument)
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
