#include "InputModeGroup.h"  // verified class header (tools/adopt.py)
class InputModeGroup;

class InputModes {
public:
    static InputModes* Get();
    InputModeGroup* Group(void* name);
};



class Input {
public:
    static void AllowModes(void* text, void* name, unsigned int count);
};

// FUNCTION: 0x006DC880
void Input::AllowModes(void* text, void* name, unsigned int count)
{
    for (unsigned int i = count; i > 0; --i) {
        InputModes::Get()->Group(name)->Allow(text);
        name = (char*)name + 0x1c;
    }
}
