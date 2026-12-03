// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00442940.h"
#include <string.h>

// FUNCTION: 0x00442DA0
void Fesl::FeslUnknown_00442940::SetValue(const void *input)
{
    Callback *destination = &value;
    if (destination)
    {
        destination->dispatch = 0;
        destination->receiver = 0;
        destination->plain = 0;
        destination->word3 = 0;
        destination->word4 = 0;
        destination->word5 = 0;
    }
    if (input)
        memcpy(destination, input, sizeof(value));
}

// FUNCTION: 0x00442940
void Fesl::FeslUnknown_00442940::ReleaseValue()
{
    GetValue();
}
