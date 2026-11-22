// Candidate for 0x005110F0 GUI::ScaleformManager::SetKeyboardFilter.

#include <windows.h>

// Supply the two out-of-line string overloads missing from InputModes.h.
// Keep the header's storage and all of its existing member declarations.
#define cap cap; wstring(const wchar_t*); wstring& operator=(const wstring&)
#include "InputModes.h"
#undef cap

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x1c8];
    std::wstring keyboardFilter;
    void SetKeyboardFilter(std::wstring* field);
};
}

// FUNCTION: 0x005110F0
void GUI::ScaleformManager::SetKeyboardFilter(std::wstring* field) {
    if (field->len == 0) {
        std::wstring name(L"GUITextInput");
        static_cast<InputModes*>(InputModes::Get())->Pop(&name);
    } else {
        std::wstring name(L"GUITextInput");
        static_cast<InputModes*>(InputModes::Get())->Push(&name);
    }
    keyboardFilter = *field;
}
