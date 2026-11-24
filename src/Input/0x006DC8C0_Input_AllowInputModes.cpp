#include "InputModeGroup.h"  // verified class header (tools/adopt.py)
// InputModes.h carries an older, incompatible set of support declarations.
// Keep those declarations separate while retaining the InputModes class itself.
namespace InputModesStd { using ::std::pair; }  // InputModes.h names std::pair; <utility> came in with ECString.h
#define std InputModesStd
#define InputModeGroup InputModesInputModeGroup
#include "InputModes.h"  // verified class header (tools/adopt.py)
#undef InputModeGroup
#undef std

class Input { public: static void __cdecl AllowInputModes(unsigned int* input, void* name, unsigned int count); };
// FUNCTION: 0x006DC8C0
void __cdecl Input::AllowInputModes(unsigned int* input, void* name, unsigned int count)
{
    for (unsigned int i = count; i > 0; --i) {
        // Group forwards GroupAt's result in EAX, despite its void declaration.
        typedef InputModeGroup* (InputModes::*GroupResult)(void*);
        (((InputModes*)InputModes::Get())->*reinterpret_cast<GroupResult>(&InputModes::Group))(name)->AllowInput(input);
        name = (char*)name + 0x1c;
    }
}
