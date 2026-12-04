// The original translation unit of the object 0x00A0F7F0..0x00A1C570 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "InputWordLegacyTypes.h"
#include "InputWord.h"
#include "InputCode.h"
#include <stddef.h>
#include "ECBase/ECString.h"
#include "LocString.h"
#include "InputMapper.h"
#include "InputNames.h"
#include "CClientOptions.h"

namespace InputCode
{
bool IsKeyboardButton(unsigned int code)
{
    return true;
}

} // namespace InputCode

#include "Gff4/BlockRef.h"
#include "CCTriggerAudioVolume.h"
#include "CCSoundObject.h"
#include "CCSoundObjectPannable.h"
#include "CClientExoApp.h"
#include "CResGFF.h"
#include "Math/Vector4f.h"
#include "Gff4/Template.h"
#include "Gff4/RootedFile.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>
#pragma intrinsic(_WriteBarrier)

// An element of the sound list, or the static default past the end.

static __forceinline float LengthXYZ(const Math::Vector4f &v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static __forceinline float LengthXYZ(__m128 v)
{
    Math::Vector4f t;
    t.v = v;
    return (float)sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
}

namespace
{
typedef InputWord StdLayoutClass0;

typedef char StdOffset0_value[offsetof(StdLayoutClass0, value) == 0x0 ? 1 : -1];

} // namespace

extern CClientOptions *g_ClientOptions;

extern Map<int, LocString> g_keyboardKeyTexts;

extern Map<int, LocString> g_mouseKeyTexts;

extern Map<int, LocString> g_axisTexts;

extern Map<int, LocString> g_triggerTexts;

extern LocString g_shiftPrefixText;

extern LocString g_ctrlPrefixText;

extern LocString g_altPrefixText;

extern LocString g_unknownKeyText;

// From src/Input/0x00880570_InputWord_MakeKeyboard.cpp
// FUNCTION: 0x00880570
unsigned int *InputWord::MakeKeyboard(unsigned int *code, unsigned int *mods)
{
    word = *code | *mods | 0x10000000;
    return &word;
}

// From src/Input/0x00880590_InputWord_MakeMouse.cpp
// FUNCTION: 0x00880590
unsigned int *InputWord::MakeMouse(unsigned int *code, unsigned int *mods)
{
    word = *code | *mods | 0x20000000;
    return (unsigned int *)this;
}

// From src/Input/0x008805B0_InputWord_MakeAxis.cpp
// FUNCTION: 0x008805B0
unsigned int *InputWord::MakeAxis(unsigned int *code)
{
    word = *code | 0x30000000;
    return &word;
}

// From src/Input/0x008805D0_InputWord_MakeGamepad.cpp
// FUNCTION: 0x008805D0
unsigned int *InputWord::MakeGamepad(unsigned int *code)
{
    word = *code | 0x40000000;
    return &word;
}

// From src/Input/0x008805F0_InputWord_StripModifiers.cpp
// FUNCTION: 0x008805F0
unsigned int *InputWord::StripModifiers(unsigned int *out) const
{
    *out = word & 0xf00fffff;
    return out;
}

// From src/Input/0x00880610_InputWord_GetCode.cpp
// FUNCTION: 0x00880610
int InputWord::GetCode()
{
    return code;
}

// From src/Input/0x00880620_InputWord_GetModifiers.cpp
// FUNCTION: 0x00880620
unsigned int InputWord::GetModifiers() const
{
    return word & 0xff00000;
}

namespace InputCode
{
// FUNCTION: 0x00880630
int __cdecl IsMouseButton(unsigned int code)
{
    if (code != 0xc && code != 0xd && code != 0xe && code != 0xf && code != 0x10 && code != 0x11 && code != 0x12 &&
        code != 0x13)
        return 0;
    return 1;
}

// FUNCTION: 0x00880670
int __cdecl IsGamepadButton(unsigned int code)
{
    if (code != 0 && code != 1 && code != 2 && code != 3 && code != 4 && code != 5 && code != 6 && code != 7 &&
        code != 8 && code != 9 && code != 0xa && code != 0xb && code != 0xc && code != 0xd && code != 0xe &&
        code != 0xf && code != 0x10 && code != 0x11 && code != 0x12 && code != 0x13 && code != 0x14 && code != 0x15 &&
        code != 0x16 && code != 0x17 && code != 0x18 && code != 0x19 && code != 0x1a && code != 0x1b && code != 0x1c &&
        code != 0x1d && code != 0x1e && code != 0x1f)
        return 0;
    return 1;
}

} // namespace InputCode

// From src/Input/0x00880740_InputWord_SetKeyboard.cpp
// FUNCTION: 0x00880740
unsigned int *InputWord::SetKeyboard(const unsigned int *code)
{
    word = *code | 0x10000000;
    return &word;
}

// From src/Input/0x00880760_InputWord_SetMouse.cpp
// FUNCTION: 0x00880760
unsigned int *InputWord::SetMouse(const unsigned int *code)
{
    word = *code | 0x20000000;
    return &word;
}

// From src/Input/0x00880780_InputWord_GetState.cpp
// FUNCTION: 0x00880780
unsigned int InputWord::GetState() const
{
    return word & 0xf0000;
}

// From src/Input/0x00880C40_InputWord_Validated.cpp

namespace
{
const unsigned DeviceMask = 0xF0000000;

const unsigned Keyboard = 0x10000000;

const unsigned Mouse = 0x20000000;

const unsigned Axis = 0x30000000;

const unsigned Gamepad = 0x40000000;

const unsigned Release = 0x10000;

const unsigned Press = 0x20000;

const unsigned DoubleClick = 0x30000;

const unsigned MouseMove = 0x40000;

const unsigned Wheel = 0x50000;

const int MouseX = 20;

const int MouseY = 21;

const int WheelUp = 22;

const int WheelDown = 23;

} // namespace

// FUNCTION: 0x008807E0
InputMapper::KeyWord __cdecl InputMapper::MergeEvent(const unsigned *keyWord, const unsigned *volatile event)
{
    InputWord converted;
    unsigned convertedState;
    const unsigned &first = *keyWord;
    if (!first)
        return KeyWord(&first, event);

    const unsigned &second = *event;
    InputWord *key = (InputWord *)&first;
    const InputWord &source = *reinterpret_cast<const InputWord *>(&second);
    unsigned keyDevice = first & DeviceMask;
    unsigned eventDevice = second & DeviceMask;
    if (keyDevice == eventDevice)
    {
        if (eventDevice == Keyboard)
            return KeyWord(&first, &second);
        if ((second & DeviceMask) == Mouse)
        {
            unsigned state = source.GetState();
            if (state == Release || state == Press || state == DoubleClick)
            {
                if (static_cast<unsigned char>(InputCode::IsMouseButton(key->GetCode())))
                    return KeyWord(&first, &second);
                if (state == Press && (key->GetCode() == WheelUp || key->GetCode() == WheelDown))
                {
                    convertedState = Wheel;
                    converted.SetMouse(&convertedState);
                    return KeyWord(&first, &converted.value);
                }
            }
            else if (state == MouseMove)
            {
                if (key->GetCode() == MouseX || key->GetCode() == MouseY)
                    return KeyWord(&first, &second);
            }
            else if (state == Wheel)
            {
                if (key->GetCode() == WheelUp || key->GetCode() == WheelDown)
                    return KeyWord(&first, &second);
                if (static_cast<unsigned char>(InputCode::IsMouseButton(key->GetCode())))
                {
                    convertedState = Press;
                    converted.SetMouse(&convertedState);
                    return KeyWord(&first, &converted.value);
                }
            }
        }
        if ((second & DeviceMask) == Axis)
            return KeyWord(&first, &second);
        if ((second & DeviceMask) == Gamepad)
        {
            int code = key->GetCode();
            if (code == 0 || code == 1 || code == 2 || code == 3 || code == 4 || code == 5 || code == 6 || code == 7 ||
                code == 8 || code == 9 || code == 10 || code == 11 || code == 12 || code == 13 || code == 14 ||
                code == 15 || code == 16 || code == 17 || code == 18 || code == 19 || code == 20 || code == 21 ||
                code == 22 || code == 23 || code == 24 || code == 25 || code == 26 || code == 27 || code == 28 ||
                code == 29 || code == 30 || code == 31)
                return KeyWord(&first, &second);
        }
    }
    else if (keyDevice == Keyboard && eventDevice == Mouse)
    {
        if (source.GetState() == Press)
        {
            convertedState = Press;
            converted.SetKeyboard(&convertedState);
            return KeyWord(&first, &converted.value);
        }
        if (source.GetState() == Release)
        {
            convertedState = Release;
            converted.SetKeyboard(&convertedState);
            return KeyWord(&first, &converted.value);
        }
        if (source.GetState() == Wheel)
        {
            convertedState = Press;
            converted.SetKeyboard(&convertedState);
            return KeyWord(&first, &converted.value);
        }
    }
    else if (keyDevice == Mouse && eventDevice == Keyboard)
    {
        if (static_cast<unsigned char>(InputCode::IsMouseButton(key->GetCode())))
        {
            if (source.GetState() == Press)
            {
                convertedState = Press;
                converted.SetMouse(&convertedState);
                return KeyWord(&first, &converted.value);
            }
            if (source.GetState() == Release)
            {
                convertedState = Release;
                converted.SetMouse(&convertedState);
                return KeyWord(&first, &converted.value);
            }
        }
        else if ((key->GetCode() == WheelUp || key->GetCode() == WheelDown) && source.GetState() == Press)
        {
            convertedState = Wheel;
            converted.SetMouse(&convertedState);
            return KeyWord(&first, &converted.value);
        }
    }
    return KeyWord();
}

// FUNCTION: 0x00880C40
InputWord *__cdecl InputWord::Validated(InputWord *out, unsigned int unused, InputWord *word)
{
    if (word->value != 0)
    {
        unsigned int kind = word->value & 0xf0000000;
        if ((word->value & 0xf0000000) == 0x10000000 && InputCode::IsKeyboardButton(word->GetCode()))
            goto copy;
        if ((word->value & 0xf0000000) == 0x20000000 &&
            static_cast<unsigned char>(InputCode::IsMouseButton(word->GetCode())))
            goto copy;
        if ((word->value & 0xf0000000) == 0x40000000 &&
            static_cast<unsigned char>(InputCode::IsGamepadButton(word->GetCode())))
            goto copy;
        out->value = 0;
        return out;
    }
copy:
    out->CopyDword(&word->value);
    return out;
}

// FUNCTION: 0x00881090
ECBase::ECString InputWord::ToDisplayText() const
{
    if (value == 0)
    {
        return ECBase::ECString(L"");
    }
    ECBase::ECString text;
    switch (value & 0xF0000000)
    {
    case 0x10000000: {
        int code = value & 0xFFFF;
        text = *g_keyboardKeyTexts.GetOrDefault(code).GetText();
        break;
    }
    case 0x20000000:
        if (g_ClientOptions->swapMouseButtons.Get())
        {
            if (const_cast<InputWord *>(this)->GetCode() == 13)
            {
                int code = 12;
                text = *g_mouseKeyTexts.GetOrDefault(code).GetText();
                break;
            }
            if (const_cast<InputWord *>(this)->GetCode() == 12)
            {
                int code = 13;
                text = *g_mouseKeyTexts.GetOrDefault(code).GetText();
                break;
            }
        }
        {
            int code = const_cast<InputWord *>(this)->GetCode();
            text = *g_mouseKeyTexts.GetOrDefault(code).GetText();
        }
        break;
    case 0x30000000: {
        int code = value & 0xFFFF;
        text = *g_axisTexts.GetOrDefault(code).GetText();
        break;
    }
    case 0x40000000: {
        int code = value & 0xFFFF;
        text = *g_triggerTexts.GetOrDefault(code).GetText();
        break;
    }
    }
    if (text.empty())
    {
        text = *g_unknownKeyText.GetText();
    }
    if (value & 0x100000)
    {
        text = *g_shiftPrefixText.GetText() + text;
    }
    if (value & 0x400000)
    {
        text = *g_altPrefixText.GetText() + text;
    }
    if (value & 0x200000)
    {
        text = *g_ctrlPrefixText.GetText() + text;
    }
    return text;
}

// From src/Input/0x008823C0_InputWord_Parse.cpp
// FUNCTION: 0x008823C0
unsigned int *InputWord::Parse(ECBase::ECString *text)
{
    value = 0;
    ECBase::ECDynArray<ECBase::ECString> parts(0);
    text->Split(L"+", &parts);
    if (parts.size() != 0)
    {
        unsigned int flags = 0;
        for (unsigned int i = 0; i < parts.size() - 1; ++i)
        {
            if (parts.GetOrDefault(i)->Trim(L" \t").EqualsNoCase(L"shift"))
            {
                flags |= 0x100000;
            }
            else
            {
                if (parts.GetOrDefault(i)->Trim(L" \t").EqualsNoCase(L"control"))
                {
                    flags |= 0x200000;
                }
                else
                {
                    if (parts.GetOrDefault(i)->Trim(L" \t").EqualsNoCase(L"alt"))
                        flags |= 0x400000;
                }
            }
        }
        ECBase::ECString last = parts.Back().Trim(L" \t");
        if (InputNames::Get()->HasName(last))
        {
            unsigned int named;
            value = *InputNames::Get()->WordOf(&named, last) | flags;
        }
    }
    return &value;
}

// From src/Input/0x0088E560_InputWord_ToIniText.cpp
// FUNCTION: 0x0088E560
ECBase::ECString InputWord::ToIniText() const
{
    if (value == 0)
    {
        return L"";
    }
    ECBase::ECString text(L"");
    if (value & 0x100000)
        text.append(L"Shift + ");
    if (value & 0x400000)
        text.append(L"Alt + ");
    if (value & 0x200000)
        text.append(L"Control + ");
    unsigned int local50;
    unsigned int *word = StripModifiers(&local50);
    text.append(InputNames::Get()->NameOf(word));
    return text;
}

// FUNCTION: 0x00A11120
int CCTriggerAudioVolume::GetTriggerKind()
{
    return 4;
}

// FUNCTION: 0x00A12A40
__declspec(noinline) InputWord *InputWord::CopyDword(const unsigned int *src)
{
    value = *src;
    return this;
}

// Folded with Stub::CopyDword (0x00A12A40) — used by InputRegisterActions.cpp.
__declspec(noinline) InputWord::InputWord(const unsigned int &encoded)
{
    value = encoded;
}
