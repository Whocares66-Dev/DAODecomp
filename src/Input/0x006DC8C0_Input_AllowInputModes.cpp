#include "InputModeGroup.h"  // verified class header (tools/adopt.py)
#include "InputModes.h"

class Input { public: static void __cdecl AllowInputModes(unsigned int* input, const ECBase::ECString* names, unsigned int count); };
// FUNCTION: 0x006DC8C0
void __cdecl Input::AllowInputModes(unsigned int* input, const ECBase::ECString* names, unsigned int count)
{
    for (unsigned int i = count; i > 0; --i) {
        ((InputModes*)InputModes::Get())->Group(*names).AllowInput(input);
        ++names;
    }
}
