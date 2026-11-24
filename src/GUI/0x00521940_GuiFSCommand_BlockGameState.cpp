#include "InputModeGroup.h"

#include "InputModes.h"

#include "Input/InputNameTable.h"

class GuiFSCommand {
public:
    static void BlockGameState(int unused, const char* text);
};

// FUNCTION: 0x00521940
void GuiFSCommand::BlockGameState(int unused, const char* text)
{
    ECBase::ECString local64(text);
    unsigned pos = local64.find(L' ', 0);
    ECBase::ECString local2c = local64.CheckedSubstring(0, pos);
    ECBase::ECString local48 = local64.CheckedSubstring(pos + 1, 0xffffffff);
    unsigned input = Input::InputNameTable::Get()->GetId(local48);
    ((InputModes*)InputModes::Get())->Group(local2c).BarInput(&input);
}
