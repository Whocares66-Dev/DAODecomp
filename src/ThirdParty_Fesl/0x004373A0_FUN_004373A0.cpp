#include <string.h>
typedef const char* (__thiscall *StringMethod)(void*);
// Compares the strings returned by virtual methods without regard to case.
// FUNCTION: 0x004373A0
int FUN_004373A0(void* a, void* b)
{
    return _stricmp((*(StringMethod**)a)[1](a), (*(StringMethod**)b)[1](b));
}
