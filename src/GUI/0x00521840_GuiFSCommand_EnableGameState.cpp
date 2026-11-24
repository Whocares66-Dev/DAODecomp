#include <windows.h>
#include "ECBase/ECString.h"

#include "Input/InputNameTable.h"

#include "InputModes.h"

#include "InputModeGroup.h"


class GuiFSCommand {
public:
    static void EnableGameState(int unused, const char* text);
};

// FUNCTION: 0x00521840
void GuiFSCommand::EnableGameState(int unused, const char* text)
{
    ECBase::ECString name(text);
    unsigned idx = name.find(L' ', 0);
    ECBase::ECString group = name.CheckedSubstring(0, idx);
    ECBase::ECString action = name.CheckedSubstring(idx + 1, 0xffffffff);
    unsigned int id = Input::InputNameTable::Get()->GetId(action);
    ((InputModes*)InputModes::Get())->Group(group).AllowInput(&id);
}

