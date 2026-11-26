#include <stdio.h>
#include <Fesl/FeslDate.h>

// FUNCTION: 0x0041D920
int Fesl::FeslDate::ToString(char* buffer, unsigned int size)
{
    int m = month;
    return _snprintf(buffer, size, "%3s-%d-%d", FUN_0041D730(&m), (int)day, (int)year);
}
