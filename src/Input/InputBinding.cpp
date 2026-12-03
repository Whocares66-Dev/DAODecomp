#include "Input/InputBinding.h"

// FUNCTION: 0x00891090
InputBinding::InputBinding()
{
    firstKey = 0;
    secondKey = 0;
    hasFirstKey = 0;
    hasSecondKey = 0;
}

// FUNCTION: 0x008910A0
InputBinding::InputBinding(int key)
{
    firstKey = key;
    secondKey = 0;
    hasFirstKey = 1;
    hasSecondKey = 0;
}

// FUNCTION: 0x008910C0
InputBinding::InputBinding(int key1, int key2)
{
    firstKey = key1;
    secondKey = key2;
    hasFirstKey = 1;
    hasSecondKey = 1;
}

// FUNCTION: 0x008910E0
int *InputBinding::FirstKey(int *out)
{
    *out = firstKey;
    return out;
}

// FUNCTION: 0x008910F0
int *InputBinding::SecondKey(int *out)
{
    *out = secondKey;
    return out;
}
