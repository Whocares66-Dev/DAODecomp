#include "../../include/InputModeGroup.h"

void __cdecl _invalid_parameter_noinfo();

// From src/Input/0x0088E690_InputModeGroup_SetAllowAllText.cpp
// FUNCTION: 0x0088E690
void InputModeGroup::SetAllowAllText(bool value)
{
    allowAllText = value;
}

// From src/Input/0x0088EC00_InputModeGroup_AllowsInput.cpp
// FUNCTION: 0x0088EC00
bool InputModeGroup::AllowsInput(int* key)
{
    unsigned iVar1 = (unsigned)p1.m.head;
    unsigned it[2];
    unsigned* puVar2 = p1.m.find(it, (const unsigned int*)key);
    if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)&p1.m)
    {
        _invalid_parameter_noinfo();
    }
    return puVar2[1] != iVar1;
}

// From src/Input/0x0088EC40_InputModeGroup_BarsInput.cpp
// FUNCTION: 0x0088EC40
int InputModeGroup::BarsInput(int* key)
{
    if (!unk1 || AllowsInput(key))
    {
        std::map<unsigned int, unsigned int>* m = &p2.m;
        unsigned iVar1 = (unsigned)m->head;
        unsigned it[2];
        unsigned* puVar2 = m->find(it, (const unsigned int*)key);
        if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)m)
        {
            _invalid_parameter_noinfo();
        }
        if (puVar2[1] == iVar1)
        {
            return 0;
        }
    }
    return 1;
}

// From src/Input/0x0088F1D0_InputModeGroup_AllowsText.cpp
// FUNCTION: 0x0088F1D0
int InputModeGroup::AllowsText(const std::wstring& text)
{
    if (!allowAllText)
    {
        int iVar1 = (unsigned)unkText30.data.first.head;
        unsigned it[2];
        unsigned* puVar2 = unkText30.data.first.find(it, &text);
        if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)&unkText30.data.first)
        {
            _invalid_parameter_noinfo();
        }
        if ((int)puVar2[1] == iVar1)
        {
            return false;
        }
    }
    return true;
}

// From src/Input/0x0088F220_InputModeGroup_BarsText.cpp
// FUNCTION: 0x0088F220
int InputModeGroup::BarsText(const std::wstring& text)
{
    if (!unk0 || (unsigned char)AllowsText(text))
    {
        std::map<std::wstring, bool>* m = &unkText5c.data.first;
        unsigned iVar1 = (unsigned)m->head;
        unsigned it[2];
        unsigned* puVar2 = m->find(it, &text);
        if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)m)
        {
            _invalid_parameter_noinfo();
        }
        if (puVar2[1] == iVar1)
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
    unsigned iVar1 = (unsigned)p1.m.head;
    unsigned buf[5];
    unsigned* puVar2 = p1.m.find(buf, input);
    if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)&p1.m)
    {
        _invalid_parameter_noinfo();
    }
    if (puVar2[1] == iVar1)
    {
        buf[0] = *input;
        ((unsigned char*)buf)[4] = 1;
        p1.m.FUN_00842950((void*)&buf[2], buf);
    }
}

// From src/Input/0x0088F7B0_InputModeGroup_BarInput.cpp
// FUNCTION: 0x0088F7B0
void InputModeGroup::BarInput(unsigned int* input)
{
    int iVar1 = (unsigned)p2.m.head;
    struct { int key; unsigned char flag; } kf;
    unsigned* puVar2 = p2.m.find((unsigned*)&kf, input);
    if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)&p2.m)
    {
        _invalid_parameter_noinfo();
    }
    if ((int)puVar2[1] == iVar1)
    {
        unsigned out[3];
        kf.key = *(int*)input;
        kf.flag = 1;
        p2.m.FUN_00842950(out, (const unsigned int*)&kf.key);
    }
}

// From src/Input/0x0088F810_InputModeGroup_Allow.cpp
// FUNCTION: 0x0088F810
void InputModeGroup::Allow(void* text)
{
    int iVar1 = (unsigned)unkText30.data.first.head;
    unsigned it[2];
    unsigned* puVar2 = unkText30.data.first.find(it, (const std::wstring*)text);
    if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)&unkText30.data.first)
    {
        _invalid_parameter_noinfo();
    }
    if ((int)puVar2[1] == iVar1)
    {
        unsigned char flag = 1;
        ((TextSet*)&unkText30.data.first)->Insert(text, &flag);
    }
}

// From src/Input/0x0088F860_InputModeGroup_Bar.cpp
// FUNCTION: 0x0088F860
void InputModeGroup::Bar(void* text)
{
    int iVar1 = (unsigned)unkText5c.data.first.head;
    unsigned it[2];
    unsigned* puVar2 = unkText5c.data.first.find(it, (const std::wstring*)text);
    if (*(void**)puVar2 == 0 || *(void**)puVar2 != (void*)&unkText5c.data.first)
    {
        _invalid_parameter_noinfo();
    }
    if ((int)puVar2[1] == iVar1)
    {
        unsigned char flag = 1;
        ((TextSet*)&unkText5c.data.first)->Insert(text, &flag);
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



