#include <stdio.h>
#pragma pack(push,1)
struct Buffer { char first; int words[7]; short tail; char last; };
#pragma pack(pop)
typedef struct { void FUN_00424690(const char*, const char*); } FeslContext;
// Formats a mask as a comma-separated list of bit indices and forwards it.
// FUNCTION: 0x004277E0
void FUN_004277E0(FeslContext* object, const char* name, unsigned mask)
{
    Buffer buffer = {0};
    char* p = (char*)&buffer;
    bool first = true;
    for (int i = 0; i < 7; ++i) {
        unsigned bit;
        switch (i) {
        case 0: bit = 1; break;
        case 1: bit = 2; break;
        case 2: bit = 4; break;
        case 3: bit = 8; break;
        case 4: bit = 16; break;
        case 5: bit = 32; break;
        case 6: bit = 64; break;
        default: bit = 1; break;
        }
        if (mask & bit) {
            int n; if (first) { first = false; n = sprintf((char*)&buffer, "%d", i); } else { n = sprintf(p, ",%d", i); } p += n;
        }
    }
    object->FUN_00424690(name, (char*)&buffer);
}





