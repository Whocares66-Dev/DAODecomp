#include <wchar.h>
#include "CResRef.h"
int __cdecl tolower(int c);

// FUNCTION: 0x00A2A140
CResRef CResRef::SetFromWideCString(const wchar_t* name) {
    char* data = (char*)this;
    memset(data + 0x21, 0, 0x20);
    if (name != 0) {
        int len = (int)wcslen(name);
        unsigned i = 0;
        do {
            if (i >= (unsigned)len) {
                break;
            }
            data[0x21 + i] = (char)tolower((int)(char)name[i]);
            i++;
        } while (i < 0x20);
    }
    return *this;
}