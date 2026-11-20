#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <ctype.h>
// Hashes bytes in reverse order after converting them to lowercase.
// FUNCTION: 0x0090F100
unsigned __stdcall FUN_0090F100(const unsigned char* text, unsigned length, unsigned initial)
{
    unsigned hash = initial;
    for (unsigned i = length; i > 0;) {
 int c = text[i-1]; --i; _ReadWriteBarrier();
 hash = tolower(c) ^ (hash * 33);
 }
    return hash;
}

