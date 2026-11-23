#include "../../include/InputWordLegacyTypes.h"
#include "../../include/InputWord.h"



namespace InputCode {
bool IsKeyboardButton(unsigned int code) { return true; }
}

namespace InputCode {
bool IsMouseButton(unsigned int code) { if(code!=12 && code!=13 && code!=14 && code!=15 && code!=16 && code!=17 && code!=18 && code!=19) return false; return true; }
}

namespace InputCode {
bool IsGamepadButton(unsigned int code) { return code <= 31; }
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class InputNames {
public:
    static InputNames* Get();
    bool HasName(const ECBase::ECString& name);
    InputWord WordOf(const ECBase::ECString& name);
std::wstring NameOf(unsigned int* word);
};

__forceinline ECBase::ECString* ElemAt(std::vector<std::wstring>& v, unsigned int i) {
    return (v.first == 0 || i >= v.size())
        ? (ECBase::ECString*)&ECBase::ECDynArray<ECBase::ECString>::s_default
        : (ECBase::ECString*)(v.first + i);
}

#include <stddef.h>
namespace {
typedef InputWord StdLayoutClass0;
typedef char StdOffset0_value[offsetof(StdLayoutClass0, value) == 0x0 ? 1 : -1];
}

// From src/Input/0x00880570_InputWord_MakeKeyboard.cpp
// FUNCTION: 0x00880570
unsigned int* InputWord::MakeKeyboard(unsigned int* code, unsigned int* mods) {
    word = *code | *mods | 0x10000000;
    return &word;
}

// From src/Input/0x00880590_InputWord_MakeMouse.cpp
// FUNCTION: 0x00880590
unsigned int* InputWord::MakeMouse(unsigned int* code, unsigned int* mods) {
    word = *code | *mods | 0x20000000;
    return (unsigned int*)this;
}

// From src/Input/0x008805B0_InputWord_MakeAxis.cpp
// FUNCTION: 0x008805B0
unsigned int* InputWord::MakeAxis(unsigned int* code) {
    word = *code | 0x30000000;
    return &word;
}

// From src/Input/0x008805D0_InputWord_MakeGamepad.cpp
// FUNCTION: 0x008805D0
unsigned int* InputWord::MakeGamepad(unsigned int* code) {
    word = *code | 0x40000000;
    return &word;
}

// From src/Input/0x008805F0_InputWord_StripModifiers.cpp
// FUNCTION: 0x008805F0
unsigned int* InputWord::StripModifiers(unsigned int* out) const {
    *out = word & 0xf00fffff;
    return out;
}

// From src/Input/0x00880610_InputWord_GetCode.cpp
// FUNCTION: 0x00880610
int InputWord::GetCode()
{
    return unk0;
}

// From src/Input/0x00880620_InputWord_GetModifiers.cpp
// FUNCTION: 0x00880620
unsigned int InputWord::GetModifiers() const {
    return word & 0xff00000;
}

// From src/Input/0x00880740_InputWord_SetKeyboard.cpp
// FUNCTION: 0x00880740
unsigned int* InputWord::SetKeyboard(const unsigned int* code) {
    word = *code | 0x10000000;
    return &word;
}

// From src/Input/0x00880760_InputWord_SetMouse.cpp
// FUNCTION: 0x00880760
unsigned int* InputWord::SetMouse(const unsigned int* code) {
    word = *code | 0x20000000;
    return &word;
}

// From src/Input/0x00880780_InputWord_GetState.cpp
// FUNCTION: 0x00880780
unsigned int InputWord::GetState() const {
    return word & 0xf0000;
}

// From src/Input/0x00880C40_InputWord_Validated.cpp
// FUNCTION: 0x00880C40
InputWord* __cdecl InputWord::Validated(InputWord* out, unsigned int unused, InputWord* word) {
    if (word->value != 0) {
        unsigned int kind = word->value & 0xf0000000;
        if ((word->value & 0xf0000000) == 0x10000000 && InputCode::IsKeyboardButton(word->GetCode())) goto copy;
        if ((word->value & 0xf0000000) == 0x20000000 && InputCode::IsMouseButton(word->GetCode())) goto copy;
        if ((word->value & 0xf0000000) == 0x40000000 && InputCode::IsGamepadButton(word->GetCode())) goto copy;
        out->value = 0;
        return out;
    }
copy:
    out->CopyDword(word);
    return out;
}

// From src/Input/0x008823C0_InputWord_Parse.cpp
// FUNCTION: 0x008823C0
unsigned int* InputWord::Parse(ECBase::ECString* text) {
    value = 0;
    std::vector<std::wstring> parts(0);
    text->Split(L"+", &parts);
    if (parts.size() != 0) {
        unsigned int flags = 0;
        for (unsigned int i = 0; i < parts.size() - 1; ++i) {
            if (ElemAt(parts, i)->Trim(L" \t").EqualsNoCase(L"shift")) { flags |= 0x100000; } else {
            if (ElemAt(parts, i)->Trim(L" \t").EqualsNoCase(L"control")) { flags |= 0x200000; } else {
            if (ElemAt(parts, i)->Trim(L" \t").EqualsNoCase(L"alt")) flags |= 0x400000;
            }}
        }
        ECBase::ECString last = ((ECBase::ECString*)parts.back())->Trim(L" \t");
        if (InputNames::Get()->HasName(last)) {
            value = InputNames::Get()->WordOf(last).value | flags;
        }
    }
    return &value;
}

// From src/Input/0x0088E560_InputWord_ToIniText.cpp
// FUNCTION: 0x0088E560
std::wstring InputWord::ToIniText() const {
    if (value == 0) {
        return L"";
    }
    std::wstring text(L"");
    if (value & 0x100000) text.append(L"Shift + ");
    if (value & 0x400000) text.append(L"Alt + ");
    if (value & 0x200000) text.append(L"Control + ");
    unsigned int local50;
    unsigned int* word = StripModifiers(&local50);
    text.append(InputNames::Get()->NameOf(word));
    return text;
}
