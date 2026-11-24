#include "../../include/InputModeGroup.h"

// From src/Input/0x0088E690_InputModeGroup_SetAllowAllText.cpp
// FUNCTION: 0x0088E690
void InputModeGroup::SetAllowAllText(bool value)
{
    allowAllText = value;
}

// From src/Input/0x0088EC00_InputModeGroup_AllowsInput.cpp
// FUNCTION: 0x0088EC00
bool InputModeGroup::AllowsInput(unsigned int* key)
{
    return p1.map.find(*key) != p1.map.end();
}

// From src/Input/0x0088EC40_InputModeGroup_BarsInput.cpp
// FUNCTION: 0x0088EC40
int InputModeGroup::BarsInput(unsigned int* key)
{
    if (!unk1 || AllowsInput(key))
    {
        if (p2.map.find(*key) == p2.map.end())
        {
            return 0;
        }
    }
    return 1;
}

// From src/Input/0x0088F1D0_InputModeGroup_AllowsText.cpp
// FUNCTION: 0x0088F1D0
int InputModeGroup::AllowsText(const ECBase::ECString& text)
{
    if (!allowAllText)
    {
        if (unkText30.map.find(text) == unkText30.map.end())
        {
            return false;
        }
    }
    return true;
}

// From src/Input/0x0088F220_InputModeGroup_BarsText.cpp
// FUNCTION: 0x0088F220
int InputModeGroup::BarsText(const ECBase::ECString& text)
{
    if (!unk0 || (unsigned char)AllowsText(text))
    {
        if (unkText5c.map.find(text) == unkText5c.map.end())
        {
            return 0;
        }
    }
    return 1;
}

// From src/Input/0x0088F750_InputModeGroup_AllowInput.cpp
// FUNCTION: 0x0088F750
void InputModeGroup::AllowInput(unsigned int* input)
{
    if (p1.map.find(*input) == p1.map.end())
    {
        p1.map.insert(std::pair<const unsigned int, bool>(*input, true));
    }
}

// From src/Input/0x0088F7B0_InputModeGroup_BarInput.cpp
// FUNCTION: 0x0088F7B0
void InputModeGroup::BarInput(unsigned int* input)
{
    if (p2.map.find(*input) == p2.map.end())
    {
        p2.map.insert(std::pair<const unsigned int, bool>(*input, true));
    }
}

// From src/Input/0x0088F810_InputModeGroup_Allow.cpp
// FUNCTION: 0x0088F810
void InputModeGroup::Allow(const ECBase::ECString& text)
{
    if (unkText30.map.find(text) == unkText30.map.end())
    {
        unsigned char flag = 1;
        unkText30.Insert(text, flag);
    }
}

// From src/Input/0x0088F860_InputModeGroup_Bar.cpp
// FUNCTION: 0x0088F860
void InputModeGroup::Bar(const ECBase::ECString& text)
{
    if (unkText5c.map.find(text) == unkText5c.map.end())
    {
        unsigned char flag = 1;
        unkText5c.Insert(text, flag);
    }
}

// From src/Input/0x0088FA20_InputModeGroup_operator.cpp
// FUNCTION: 0x0088FA20
InputModeGroup& InputModeGroup::operator=(const InputModeGroup& other)
{
    unk0 = other.unk0;
    unk1 = other.unk1;
    p1 = other.p1;
    p2 = other.p2;
    allowAllText = other.allowAllText;
    unkText30 = other.unkText30;
    unkText5c = other.unkText5c;
    return *this;
}

// From src/Input/0x0088FB30_InputModeGroup_InputModeGroup_constInputModeGroup.cpp
// FUNCTION: 0x0088FB30
InputModeGroup::InputModeGroup(const InputModeGroup& other)
    : unk0(other.unk0), unk1(other.unk1), p1(other.p1),
      p2(other.p2), allowAllText(other.allowAllText),
      unkText30(other.unkText30), unkText5c(other.unkText5c)
{
}

// From src/Input/0x0088FBF0_InputModeGroup_InputModeGroup.cpp
// FUNCTION: 0x0088FBF0
InputModeGroup::InputModeGroup()
    : unk0(0), unk1(0), p1(), p2(), allowAllText(0), unkText30(false), unkText5c(false)
{
}

// From src/Input/0x0088FCB0_InputModeGroup_InputModeGroup.cpp
// FUNCTION: 0x0088FCB0
InputModeGroup::~InputModeGroup()
{
}
