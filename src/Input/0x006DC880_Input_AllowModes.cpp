#include "InputModeGroup.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include "InputModes.h"

class Input {
public:
    static void AllowModes(const ECBase::ECString& text, const ECBase::ECString* names, unsigned int count);
};

// FUNCTION: 0x006DC880
void Input::AllowModes(const ECBase::ECString& text, const ECBase::ECString* names, unsigned int count)
{
    for (unsigned int i = count; i > 0; --i) {
        static_cast<InputModes*>(InputModes::Get())->Group(*names).Allow(text);
        ++names;
    }
}
