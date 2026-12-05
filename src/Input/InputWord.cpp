// The original translation unit of the object 0x00880570..0x0088E690 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "InputWordLegacyTypes.h"
#include "InputWord.h"
#include "InputCode.h"
#include "InputMapper.h"
#include "InputMapper/KeyWord.h"
#include "InputNames.h"
#include "CClientOptions.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "LocString.h"
#include "WStringMap.h"
#include "ECBase/ECString.h"
#include "CCTriggerAudioVolume.h"
#include <stddef.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace InputCode
{
bool IsKeyboardButton(unsigned int code)
{
    return true;
}

} // namespace InputCode

namespace
{
typedef InputWord StdLayoutClass0;

typedef char StdOffset0_value[offsetof(StdLayoutClass0, value) == 0x0 ? 1 : -1];

} // namespace
extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

Map<int, LocString> g_keyboardKeyTexts((LocString()));

Map<int, LocString> g_mouseKeyTexts((LocString()));

Map<int, LocString> g_axisTexts((LocString()));

Map<int, LocString> g_triggerTexts((LocString()));

LocString g_shiftPrefixText;

LocString g_ctrlPrefixText;

LocString g_altPrefixText;

LocString g_unknownKeyText;

WStringMap<unsigned int> InputMapper::s_keyCodesByName(0);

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

// From src/Input/0x00880790_InputMapper_KeyWord_KeyWord.cpp
// FUNCTION: 0x00880790
InputMapper::KeyWord::KeyWord(const unsigned int *first, const unsigned int *second) : word(*first), state(*second)
{
}

// From src/Input/0x008807B0_InputMapper_KeyWord_StripModifiers.cpp
// FUNCTION: 0x008807B0
InputMapper::KeyWord InputMapper::KeyWord::StripModifiers()
{
    unsigned int tmp;
    return InputMapper::KeyWord(((InputWord *)this)->StripModifiers(&tmp), &state.value);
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

// From src/Input/0x00880BE0_InputMapper_KeyWord_operator.cpp
// FUNCTION: 0x00880BE0
bool InputMapper::KeyWord::operator<(const KeyWord &other) const
{
    if (word == other.word)
    {
        return state < other.state;
    }
    return word < other.word;
}

// From src/Input/0x00880C00_InputMapper_KeyWord_operator.cpp
// FUNCTION: 0x00880C00
int InputMapper::KeyWord::operator==(const unsigned int *other) const
{
    if (word == other[0] && state == other[1])
    {
        return 1;
    }
    return 0;
}

// From src/Input/0x00880C20_InputMapper_KeyWord_operator.cpp
// FUNCTION: 0x00880C20
bool InputMapper::KeyWord::operator!=(const unsigned int *other)
{
    return !static_cast<unsigned char>(static_cast<const KeyWord *>(this)->operator==(other));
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

// FUNCTION: 0x00880FF0
template <> inline __declspec(noinline) LocString &Map<int, LocString>::GetOrDefault(const int &key)
{
    Tree::iterator found;
    found = entries.find(key);
    return found != entries.end() ? found->second : defaultValue;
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

// FUNCTION: 0x00881AA0
bool InputNames::HasName(const ECBase::ECString &name)
{
    return byName.map.find(name) != byName.map.end();
}

template <> WStringMap<InputNames::Word>::WStringMap(InputNames::Word defaultValue);

template <> InputNames::TextTable<InputNames::Word>::TextTable(ECBase::ECString text);

// FUNCTION: 0x00881C70
template <> bool Map<int, LocString>::Insert(const int &key, const LocString &value)
{
    return entries.insert(std::pair<const int, LocString>(key, value)).second;
}

// FUNCTION: 0x00882010
void InputNames::Register(const unsigned int *word, const ECBase::ECString &name)
{
    const Word &key = *reinterpret_cast<const Word *>(word);
    if (byWord.entries.find(key) == byWord.entries.end())
    {
    }
    byWord.entries[key] = name;
    byName.map[name].value = *word;
}

// From src/Input/0x00882070_InputNames_NameOf.cpp
// FUNCTION: 0x00882070
ECBase::ECString InputNames::NameOf(const unsigned int *word)
{
    const Word &key = *reinterpret_cast<const Word *>(word);
    if (byWord.entries.find(key) == byWord.entries.end())
    {
        return ECBase::ECString(L"---<ERROR - Unregistered value >---");
    }
    ECBase::ECString &name = byWord.entries[key];
    return name;
}

// FUNCTION: 0x008820F0
unsigned int *InputNames::WordOf(unsigned int *out, const ECBase::ECString &name)
{
    if (byName.map.find(name) == byName.map.end())
    {
        *out = 0;
        return out;
    }
    *out = byName.map[name].value;
    return out;
}

// FUNCTION: 0x00882160
template <> InputNames::TextTable<InputNames::Word>::TextTable(ECBase::ECString text)
{
    this->text = text;
}

// FUNCTION: 0x00882200
template <> WStringMap<InputNames::Word>::WStringMap(InputNames::Word defaultValue)
{
    this->defaultValue = defaultValue;
}

// FUNCTION: 0x00882280
InputNames::InputNames() : byWord(ECBase::ECString()), byName(Word())
{
}

// FUNCTION: 0x008822F0
InputNames::~InputNames()
{
}

// FUNCTION: 0x00882350
InputNames *InputNames::Get()
{
    static InputNames s_instance;
    return &s_instance;
}

// Same-TU callees (0x00880570..0x00881C70) and WStringMap::Insert template
// body: VC8 sees their bodies don't escape const-ref scalar temporaries and
// packs all 716 into 2 stack slots!
unsigned int *InputWord::MakeKeyboard(const unsigned int &code, const unsigned int &mods)
{
    word = code | mods | 0x10000000;
    return &word;
}

unsigned int *InputWord::MakeMouse(const unsigned int &code, const unsigned int &mods)
{
    word = code | mods | 0x20000000;
    return &word;
}

unsigned int *InputWord::MakeAxis(const unsigned int &code)
{
    word = code | 0x30000000;
    return &word;
}

unsigned int *InputWord::MakeGamepad(const unsigned int &code)
{
    word = code | 0x40000000;
    return &word;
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

#define ADD_KEY_KB(row, code, name)                                                                                    \
    bOk = table->GetIntByRowId(row, col, &strref) && bOk;                                                              \
    text.SetStringId(strref);                                                                                          \
    g_keyboardKeyTexts.Insert(code, text);                                                                             \
    s_keyCodesByName.Insert(name, code);                                                                               \
    InputNames::Get()->Register(InputWord().MakeKeyboard((unsigned int)(code), 0u), name)
#define ADD_KEY_MOUSE(row, code, name)                                                                                 \
    bOk = table->GetIntByRowId(row, col, &strref) && bOk;                                                              \
    text.SetStringId(strref);                                                                                          \
    g_mouseKeyTexts.Insert(code, text);                                                                                \
    s_keyCodesByName.Insert(name, code);                                                                               \
    InputNames::Get()->Register(InputWord().MakeMouse((unsigned int)(code), 0u), name)
#define ADD_KEY_AXIS(row, code, name)                                                                                  \
    bOk = table->GetIntByRowId(row, col, &strref) && bOk;                                                              \
    text.SetStringId(strref);                                                                                          \
    g_axisTexts.Insert(code, text);                                                                                    \
    s_keyCodesByName.Insert(name, code);                                                                               \
    InputNames::Get()->Register(InputWord().MakeAxis((unsigned int)(code)), name)
#define ADD_KEY_GAMEPAD(row, code, name)                                                                               \
    bOk = table->GetIntByRowId(row, col, &strref) && bOk;                                                              \
    text.SetStringId(strref);                                                                                          \
    g_triggerTexts.Insert(code, text);                                                                                 \
    s_keyCodesByName.Insert(name, code);                                                                               \
    InputNames::Get()->Register(InputWord().MakeGamepad((unsigned int)(code)), name)
#define ADD_KEY_GAMEPAD_NOOK(row, code, name)                                                                          \
    table->GetIntByRowId(row, col, &strref);                                                                           \
    text.SetStringId(strref);                                                                                          \
    g_triggerTexts.Insert(code, text);                                                                                 \
    s_keyCodesByName.Insert(name, code);                                                                               \
    InputNames::Get()->Register(InputWord().MakeGamepad((unsigned int)(code)), name)

// FUNCTION: 0x00882680
void InputMapper::BuildKeyNames()
{
    C2DASource *table = g_rules->gdaStore->FindTable(0x10b);
    unsigned int col = ECBase::ECString(L"strref").Crc32();
    LocString text;
    g_shiftPrefixText.SetStringId(0x5a460);
    g_ctrlPrefixText.SetStringId(0x5b226);
    g_altPrefixText.SetStringId(0x5b227);
    g_unknownKeyText.SetStringId(0x5a461);
    int strref;
    bool bOk = true;

    ADD_KEY_KB(1, 11, L"Keyboard::Button_0");
    ADD_KEY_KB(2, 2, L"Keyboard::Button_1");
    ADD_KEY_KB(3, 3, L"Keyboard::Button_2");
    ADD_KEY_KB(4, 4, L"Keyboard::Button_3");
    ADD_KEY_KB(5, 5, L"Keyboard::Button_4");
    ADD_KEY_KB(6, 6, L"Keyboard::Button_5");
    ADD_KEY_KB(7, 7, L"Keyboard::Button_6");
    ADD_KEY_KB(8, 8, L"Keyboard::Button_7");
    ADD_KEY_KB(9, 9, L"Keyboard::Button_8");
    ADD_KEY_KB(10, 10, L"Keyboard::Button_9");
    ADD_KEY_KB(11, 30, L"Keyboard::Button_A");
    ADD_KEY_KB(12, 115, L"Keyboard::Button_Abnt_C1");
    ADD_KEY_KB(13, 126, L"Keyboard::Button_Abnt_C2");
    ADD_KEY_KB(14, 78, L"Keyboard::Button_Add");
    ADD_KEY_KB(15, 40, L"Keyboard::Button_Apostrophe");
    ADD_KEY_KB(16, 221, L"Keyboard::Button_Apps");
    ADD_KEY_KB(17, 145, L"Keyboard::Button_AT");
    ADD_KEY_KB(18, 150, L"Keyboard::Button_AX");
    ADD_KEY_KB(19, 48, L"Keyboard::Button_B");
    ADD_KEY_KB(20, 14, L"Keyboard::Button_Back");
    ADD_KEY_KB(21, 43, L"Keyboard::Button_Backslash");
    ADD_KEY_KB(22, 46, L"Keyboard::Button_C");
    ADD_KEY_KB(23, 161, L"Keyboard::Button_Calculator");
    ADD_KEY_KB(24, 58, L"Keyboard::Button_Capital");
    ADD_KEY_KB(25, 146, L"Keyboard::Button_Colon");
    ADD_KEY_KB(26, 51, L"Keyboard::Button_Comma");
    ADD_KEY_KB(27, 121, L"Keyboard::Button_Convert");
    ADD_KEY_KB(28, 32, L"Keyboard::Button_D");
    ADD_KEY_KB(29, 83, L"Keyboard::Button_Decimal");
    ADD_KEY_KB(30, 211, L"Keyboard::Button_Delete");
    ADD_KEY_KB(31, 181, L"Keyboard::Button_Divide");
    ADD_KEY_KB(32, 208, L"Keyboard::Button_Down");
    ADD_KEY_KB(33, 18, L"Keyboard::Button_E");
    ADD_KEY_KB(34, 207, L"Keyboard::Button_End");
    ADD_KEY_KB(35, 13, L"Keyboard::Button_Equals");
    ADD_KEY_KB(36, 1, L"Keyboard::Button_Escape");
    ADD_KEY_KB(37, 33, L"Keyboard::Button_F");
    ADD_KEY_KB(38, 59, L"Keyboard::Button_F1");
    ADD_KEY_KB(39, 60, L"Keyboard::Button_F2");
    ADD_KEY_KB(40, 61, L"Keyboard::Button_F3");
    ADD_KEY_KB(41, 62, L"Keyboard::Button_F4");
    ADD_KEY_KB(42, 63, L"Keyboard::Button_F5");
    ADD_KEY_KB(43, 64, L"Keyboard::Button_F6");
    ADD_KEY_KB(44, 65, L"Keyboard::Button_F7");
    ADD_KEY_KB(45, 66, L"Keyboard::Button_F8");
    ADD_KEY_KB(46, 67, L"Keyboard::Button_F9");
    ADD_KEY_KB(47, 68, L"Keyboard::Button_F10");
    ADD_KEY_KB(48, 87, L"Keyboard::Button_F11");
    ADD_KEY_KB(49, 88, L"Keyboard::Button_F12");
    ADD_KEY_KB(50, 100, L"Keyboard::Button_F13");
    ADD_KEY_KB(51, 101, L"Keyboard::Button_F14");
    ADD_KEY_KB(52, 102, L"Keyboard::Button_F15");
    ADD_KEY_KB(53, 34, L"Keyboard::Button_G");
    ADD_KEY_KB(54, 41, L"Keyboard::Button_Grave");
    ADD_KEY_KB(55, 35, L"Keyboard::Button_H");
    ADD_KEY_KB(56, 199, L"Keyboard::Button_Home");
    ADD_KEY_KB(57, 23, L"Keyboard::Button_I");
    ADD_KEY_KB(58, 210, L"Keyboard::Button_Insert");
    ADD_KEY_KB(59, 36, L"Keyboard::Button_J");
    ADD_KEY_KB(60, 37, L"Keyboard::Button_K");
    ADD_KEY_KB(61, 112, L"Keyboard::Button_Kana");
    ADD_KEY_KB(62, 148, L"Keyboard::Button_Kanji");
    ADD_KEY_KB(63, 38, L"Keyboard::Button_L");
    ADD_KEY_KB(64, 26, L"Keyboard::Button_LBracket");
    ADD_KEY_KB(65, 203, L"Keyboard::Button_Left");
    ADD_KEY_KB(66, 219, L"Keyboard::Button_LWin");
    ADD_KEY_KB(67, 50, L"Keyboard::Button_M");
    ADD_KEY_KB(68, 236, L"Keyboard::Button_Mail");
    ADD_KEY_KB(69, 237, L"Keyboard::Button_Mediaselect");
    ADD_KEY_KB(70, 164, L"Keyboard::Button_Mediastop");
    ADD_KEY_KB(71, 12, L"Keyboard::Button_Minus");
    ADD_KEY_KB(72, 55, L"Keyboard::Button_Multiply");
    ADD_KEY_KB(73, 160, L"Keyboard::Button_Mute");
    ADD_KEY_KB(74, 235, L"Keyboard::Button_Mycomputer");
    ADD_KEY_KB(75, 49, L"Keyboard::Button_N");
    ADD_KEY_KB(76, 209, L"Keyboard::Button_Next");
    ADD_KEY_KB(77, 153, L"Keyboard::Button_Nexttrack");
    ADD_KEY_KB(78, 123, L"Keyboard::Button_Noconvert");
    ADD_KEY_KB(79, 69, L"Keyboard::Button_Numlock");
    ADD_KEY_KB(80, 82, L"Keyboard::Button_NUMPAD_0");
    ADD_KEY_KB(81, 79, L"Keyboard::Button_NUMPAD_1");
    ADD_KEY_KB(82, 80, L"Keyboard::Button_NUMPAD_2");
    ADD_KEY_KB(83, 81, L"Keyboard::Button_NUMPAD_3");
    ADD_KEY_KB(84, 75, L"Keyboard::Button_NUMPAD_4");
    ADD_KEY_KB(85, 76, L"Keyboard::Button_NUMPAD_5");
    ADD_KEY_KB(86, 77, L"Keyboard::Button_NUMPAD_6");
    ADD_KEY_KB(87, 71, L"Keyboard::Button_NUMPAD_7");
    ADD_KEY_KB(88, 72, L"Keyboard::Button_NUMPAD_8");
    ADD_KEY_KB(89, 73, L"Keyboard::Button_NUMPAD_9");
    ADD_KEY_KB(90, 179, L"Keyboard::Button_NUMPAD_COMMA");
    ADD_KEY_KB(91, 156, L"Keyboard::Button_NUMPAD_ENTER");
    ADD_KEY_KB(92, 141, L"Keyboard::Button_NUMPAD_EQUALS");
    ADD_KEY_KB(93, 24, L"Keyboard::Button_O");
    ADD_KEY_KB(94, 86, L"Keyboard::Button_OEM_102");
    ADD_KEY_KB(95, 25, L"Keyboard::Button_P");
    ADD_KEY_KB(96, 197, L"Keyboard::Button_Pause");
    ADD_KEY_KB(97, 52, L"Keyboard::Button_Period");
    ADD_KEY_KB(98, 162, L"Keyboard::Button_Playpause");
    ADD_KEY_KB(99, 222, L"Keyboard::Button_Power");
    ADD_KEY_KB(100, 144, L"Keyboard::Button_Prevtrack");
    ADD_KEY_KB(101, 201, L"Keyboard::Button_Prior");
    ADD_KEY_KB(102, 16, L"Keyboard::Button_Q");
    ADD_KEY_KB(103, 19, L"Keyboard::Button_R");
    ADD_KEY_KB(104, 27, L"Keyboard::Button_RBracket");
    ADD_KEY_KB(105, 28, L"Keyboard::Button_Return");
    ADD_KEY_KB(106, 205, L"Keyboard::Button_Right");
    ADD_KEY_KB(107, 220, L"Keyboard::Button_RWin");
    ADD_KEY_KB(108, 31, L"Keyboard::Button_S");
    ADD_KEY_KB(109, 70, L"Keyboard::Button_Scroll");
    ADD_KEY_KB(110, 39, L"Keyboard::Button_Semicolon");
    ADD_KEY_KB(111, 53, L"Keyboard::Button_Slash");
    ADD_KEY_KB(112, 223, L"Keyboard::Button_Sleep");
    ADD_KEY_KB(113, 57, L"Keyboard::Button_Space");
    ADD_KEY_KB(114, 149, L"Keyboard::Button_Stop");
    ADD_KEY_KB(115, 74, L"Keyboard::Button_Subtract");
    ADD_KEY_KB(116, 183, L"Keyboard::Button_Sysrq");
    ADD_KEY_KB(117, 20, L"Keyboard::Button_T");
    ADD_KEY_KB(118, 15, L"Keyboard::Button_Tab");
    ADD_KEY_KB(119, 22, L"Keyboard::Button_U");
    ADD_KEY_KB(120, 147, L"Keyboard::Button_Underline");
    ADD_KEY_KB(121, 151, L"Keyboard::Button_Unlabeled");
    ADD_KEY_KB(122, 200, L"Keyboard::Button_Up");
    ADD_KEY_KB(123, 47, L"Keyboard::Button_V");
    ADD_KEY_KB(124, 174, L"Keyboard::Button_Volumedown");
    ADD_KEY_KB(125, 176, L"Keyboard::Button_Volumeup");
    ADD_KEY_KB(126, 17, L"Keyboard::Button_W");
    ADD_KEY_KB(127, 227, L"Keyboard::Button_Wake");
    ADD_KEY_KB(128, 234, L"Keyboard::Button_Webback");
    ADD_KEY_KB(129, 230, L"Keyboard::Button_Webfavorites");
    ADD_KEY_KB(130, 233, L"Keyboard::Button_Webforward");
    ADD_KEY_KB(131, 178, L"Keyboard::Button_Webhome");
    ADD_KEY_KB(132, 231, L"Keyboard::Button_Webrefresh");
    ADD_KEY_KB(133, 229, L"Keyboard::Button_Websearch");
    ADD_KEY_KB(134, 232, L"Keyboard::Button_Webstop");
    ADD_KEY_KB(135, 45, L"Keyboard::Button_X");
    ADD_KEY_KB(136, 21, L"Keyboard::Button_Y");
    ADD_KEY_KB(137, 125, L"Keyboard::Button_Yen");
    ADD_KEY_KB(138, 44, L"Keyboard::Button_Z");
    g_keyboardKeyTexts.Insert(0, LocString(L""));
    s_keyCodesByName.Insert(L"Keyboard::BUTTON_NONE", 0);
    ADD_KEY_MOUSE(1000, 12, L"Mouse::LeftClick");
    ADD_KEY_MOUSE(1001, 13, L"Mouse::RightClick");
    ADD_KEY_MOUSE(1002, 14, L"Mouse::MiddleClick");
    ADD_KEY_MOUSE(1003, 15, L"Mouse::Button3");
    ADD_KEY_MOUSE(1004, 16, L"Mouse::Button4");
    ADD_KEY_MOUSE(1005, 17, L"Mouse::Button5");
    ADD_KEY_MOUSE(1006, 18, L"Mouse::Button6");
    ADD_KEY_MOUSE(1007, 19, L"Mouse::Button7");
    ADD_KEY_MOUSE(1008, 20, L"Mouse::XAxisDelta");
    ADD_KEY_MOUSE(1009, 21, L"Mouse::YAxisDelta");
    ADD_KEY_MOUSE(1010, 22, L"Mouse::WheelUp");
    ADD_KEY_MOUSE(1011, 23, L"Mouse::WheelDown");
    ADD_KEY_AXIS(2000, 0, L"Cursor::XAxis");
    ADD_KEY_AXIS(2001, 1, L"Cursor::YAxis");
    ADD_KEY_GAMEPAD(3000, 0, L"Gamepad::DPadUp");
    ADD_KEY_GAMEPAD(3001, 1, L"Gamepad::DPadDown");
    ADD_KEY_GAMEPAD(3002, 2, L"Gamepad::DPadLeft");
    ADD_KEY_GAMEPAD(3003, 3, L"Gamepad::DPadRight");
    ADD_KEY_GAMEPAD(3004, 4, L"Gamepad::Start");
    ADD_KEY_GAMEPAD(3005, 5, L"Gamepad::Back");
    ADD_KEY_GAMEPAD(3006, 6, L"Gamepad::LeftThumb");
    ADD_KEY_GAMEPAD(3007, 7, L"Gamepad::RightThumb");
    ADD_KEY_GAMEPAD(3008, 8, L"Gamepad::LeftShoulder");
    ADD_KEY_GAMEPAD(3009, 9, L"Gamepad::RightShoulder");
    ADD_KEY_GAMEPAD(3010, 10, L"Gamepad::BottomAction");
    ADD_KEY_GAMEPAD(3011, 11, L"Gamepad::RightAction");
    ADD_KEY_GAMEPAD(3012, 12, L"Gamepad::LeftAction");
    ADD_KEY_GAMEPAD(3013, 13, L"Gamepad::TopAction");
    ADD_KEY_GAMEPAD(3014, 14, L"Gamepad::LeftThumbUp");
    ADD_KEY_GAMEPAD(3015, 15, L"Gamepad::LeftThumbDown");
    ADD_KEY_GAMEPAD(3016, 16, L"Gamepad::LeftThumbLeft");
    ADD_KEY_GAMEPAD(3017, 17, L"Gamepad::LeftThumbRight");
    ADD_KEY_GAMEPAD(3018, 18, L"Gamepad::LeftThumbUpLeft");
    ADD_KEY_GAMEPAD(3019, 19, L"Gamepad::LeftThumbUpRight");
    ADD_KEY_GAMEPAD(3020, 20, L"Gamepad::LeftThumbDownLeft");
    ADD_KEY_GAMEPAD(3021, 21, L"Gamepad::LeftThumbDownRight");
    ADD_KEY_GAMEPAD(3022, 22, L"Gamepad::RightThumbUp");
    ADD_KEY_GAMEPAD(3023, 23, L"Gamepad::RightThumbDown");
    ADD_KEY_GAMEPAD(3024, 24, L"Gamepad::RightThumbLeft");
    ADD_KEY_GAMEPAD(3025, 25, L"Gamepad::RightThumbRight");
    ADD_KEY_GAMEPAD(3026, 26, L"Gamepad::RightThumbUpLeft");
    ADD_KEY_GAMEPAD(3027, 27, L"Gamepad::RightThumbUpRight");
    ADD_KEY_GAMEPAD(3028, 28, L"Gamepad::RightThumbDownLeft");
    ADD_KEY_GAMEPAD(3029, 29, L"Gamepad::RightThumbDownRight");
    ADD_KEY_GAMEPAD(3030, 30, L"Gamepad::LeftTrigger");
    ADD_KEY_GAMEPAD(3031, 31, L"Gamepad::RightTrigger");
    ADD_KEY_GAMEPAD(3032, 32, L"Gamepad::ThumbLX");
    ADD_KEY_GAMEPAD(3033, 33, L"Gamepad::ThumbLY");
    ADD_KEY_GAMEPAD(3034, 34, L"Gamepad::ThumbRX");
    ADD_KEY_GAMEPAD(3035, 35, L"Gamepad::ThumbRY");
}

LocString &dao_emit_InputMapper_MapIntLocString_GetOrDefault(Map<int, LocString> *p, const int &key)
{
    return p->GetOrDefault(key);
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

// FUNCTION: 0x00AD40D0 `dynamic initializer for 'g_shiftPrefixText''
// FUNCTION: 0x00AD40F0 `dynamic initializer for 'g_ctrlPrefixText''
// FUNCTION: 0x00AD4110 `dynamic initializer for 'g_altPrefixText''
// FUNCTION: 0x00AD4130 `dynamic initializer for 'g_unknownKeyText''
// FUNCTION: 0x00AD4150 `dynamic initializer for 'InputMapper::s_keyCodesByName''
// FUNCTION: 0x00AD8DF0 `dynamic atexit destructor for 'g_shiftPrefixText''
// FUNCTION: 0x00AD8E00 `dynamic atexit destructor for 'g_ctrlPrefixText''
// FUNCTION: 0x00AD8E10 `dynamic atexit destructor for 'g_altPrefixText''
// FUNCTION: 0x00AD8E20 `dynamic atexit destructor for 'g_unknownKeyText''
// FUNCTION: 0x00AD8E70 `dynamic atexit destructor for 'InputMapper::s_keyCodesByName''
// FUNCTION: 0x00AD8E80 `InputNames::Get'::`2'::`dynamic atexit destructor for 's_instance''
