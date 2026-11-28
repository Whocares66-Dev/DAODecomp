#include "Fesl/FeslUnknown_00442940.h"
#include <string.h>

// FUNCTION: 0x00442DA0
void Fesl::FeslUnknown_00442940::SetValue(const void *input)
{
    unsigned *destination = value;
    if (destination)
    {
        destination[0] = 0;
        destination[1] = 0;
        destination[2] = 0;
        destination[3] = 0;
        destination[4] = 0;
        destination[5] = 0;
    }
    if (input)
        memcpy(destination, input, sizeof(value));
}
