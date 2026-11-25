#include "GuiFSCommand.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "InputModes.h"


// FUNCTION: 0x0051C120
void GuiFSCommand::BlockGameStatesByDefault(int unused, const char* text)
{
    ECBase::ECString local(text);
    // Group's argument is pushed before Get is called: the call's arguments come before its object.
    static_cast<InputModes*>(InputModes::Get())->Group(local).unk1 = 1;
}
