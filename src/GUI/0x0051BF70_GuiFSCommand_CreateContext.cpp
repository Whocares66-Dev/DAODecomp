// PushContext uses the same narrow-string constructor omitted by InputModes.h.
#include "GuiFSCommand.h"
#include <windows.h>
#include "InputModes.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x0051BF70
void GuiFSCommand::CreateContext(int unused, const char* text)
{
    ECBase::ECString name(text);
    static_cast<InputModes*>(InputModes::Get())->DefineGroup(name);
}
