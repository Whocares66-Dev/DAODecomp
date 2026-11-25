#include "CResRef.h"
#include <string.h>

int __cdecl tolower(int c);

#pragma pack(push, 1)
#pragma pack(pop)

// FUNCTION: 0x00A2A0D0
void* CResRef::SetFromCString(void* out, char* name)
{
    memset(data[33], 0, 0x20);
    if (name != 0) {
        unsigned i = 0;
        do {
            if (name[i] == 0) {
                break;
            }
            int c = tolower((int)name[i]);
            data[33][i] = (char)c;
            ++i;
        } while (i < 0x20);
    }
    *(CResRef*)out = *this;
    return out;
}
