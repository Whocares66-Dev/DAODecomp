// Candidate for 0x005110F0 GUI::ScaleformManager::SetKeyboardFilter.

#include <windows.h>

// Supply the two out-of-line string overloads missing from InputModes.h.
// Keep the header's storage and all of its existing member declarations.
#include "InputModes.h"

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void PushInputMode(const ECBase::ECString& name)
{
    static_cast<InputModes*>(InputModes::Get())->Push(&name);
}
__forceinline void PopInputMode(const ECBase::ECString& name)
{
    static_cast<InputModes*>(InputModes::Get())->Pop(name);
}


namespace GUI {
class ScaleformManager {
public:
    char pad0[0x1c8];
    ECBase::ECString keyboardFilter;
    void SetKeyboardFilter(ECBase::ECString* field);
};
}

// FUNCTION: 0x005110F0
void GUI::ScaleformManager::SetKeyboardFilter(ECBase::ECString* field) {
    if (field->empty()) {
        PopInputMode(L"GUITextInput");
    } else {
        PushInputMode(L"GUITextInput");
    }
    keyboardFilter = *field;
}
