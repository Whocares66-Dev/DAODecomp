#include "Input/InputBinding.h"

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
