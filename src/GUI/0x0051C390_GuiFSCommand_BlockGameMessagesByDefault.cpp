// The shared wstring declaration omits the narrow-string constructor.
#include "GuiFSCommand.h"
#include "InputModes.h"


// FUNCTION: 0x0051C390
void GuiFSCommand::BlockGameMessagesByDefault(int unused, const char* text)
{
    ECBase::ECString local(text);
    static_cast<InputModes*>(InputModes::Get())->Group(local).unk0 = true;
}
