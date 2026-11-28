#include "Input/InputBinding.h"

// FUNCTION: 0x00891090
InputBinding::InputBinding()
{
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    unk9 = 0;
}

// FUNCTION: 0x008910A0
InputBinding::InputBinding(int key)
{
    unk0 = key;
    unk4 = 0;
    unk8 = 1;
    unk9 = 0;
}

// FUNCTION: 0x008910C0
InputBinding::InputBinding(int key1, int key2)
{
    unk0 = key1;
    unk4 = key2;
    unk8 = 1;
    unk9 = 1;
}

// FUNCTION: 0x008910E0
int *InputBinding::FirstKey(int *out)
{
    *out = unk0;
    return out;
}

// FUNCTION: 0x008910F0
int *InputBinding::SecondKey(int *out)
{
    *out = unk4;
    return out;
}
