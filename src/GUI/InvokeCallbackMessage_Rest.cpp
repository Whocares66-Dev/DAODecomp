#include "GUI/InvokeCallbackMessage.h"

Messages::ClassInfo GUI::InvokeCallbackMessage::s_classInfo = {-1, 0};
unsigned int GUI::InvokeCallbackMessage::GetType::s_guard;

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
    : Messages::GameMessage(), movieName(movie), functionName(function), argument(argument)
{
}

// The original destructor omits the derived vftable store.
namespace GUI
{
class __declspec(novtable) InvokeCallbackMessage;
}
