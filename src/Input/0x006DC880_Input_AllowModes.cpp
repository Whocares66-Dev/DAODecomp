#include "InputModeGroup.h"  // verified class header (tools/adopt.py)
#include <windows.h>
// InputModes carries older, self-contained dependency declarations. Keep
// those separate from the consolidated InputModeGroup and standard types.
namespace InputModesStd { using ::std::pair; }  // InputModes.h names std::pair; <utility> came in with ECString.h
#define std InputModesStd
#define InputModeGroup InputModesGroupLayout
#include "InputModes.h"  // verified class header (tools/adopt.py)
#undef InputModeGroup
#undef std



class Input {
public:
    static void AllowModes(void* text, void* name, unsigned int count);
};

// FUNCTION: 0x006DC880
void Input::AllowModes(void* text, void* name, unsigned int count)
{
    for (unsigned int i = count; i > 0; --i) {
        typedef InputModeGroup* (__thiscall InputModes::*GroupResult)(void*);
        (static_cast<InputModes*>(InputModes::Get())->*
            reinterpret_cast<GroupResult>(&InputModes::Group))(name)->Allow(text);
        name = (char*)name + 0x1c;
    }
}
