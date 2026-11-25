#include <string.h>
#include "CResRef.h"

int __cdecl tolower(int c);

// FUNCTION: 0x00A2A0D0
CResRef CResRef::SetFromCString(const char* name) {
    memset(((ResRef*)this)->name, 0, 0x20);
    if (name != 0) {
        unsigned i = 0;
        do {
            if (name[i] == 0) {
                break;
            }
            int c = tolower((int)name[i]);
            ((ResRef*)this)->name[i] = (char)c;
            ++i;
        } while (i < 0x20);
    }
    return *this;
}
