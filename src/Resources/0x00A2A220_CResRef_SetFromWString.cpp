#include "CResRef.h"
#include <string.h>
int __cdecl tolower(int c);

class WString {
public:
    int unk0;
    union {
        unsigned short* ptr;
        unsigned short buf[8];
    };
    int length;
    unsigned capacity;
};

#pragma pack(push, 1)
#pragma pack(pop)

// FUNCTION: 0x00A2A220
void* CResRef::SetFromWString(void* out, void* wstring) {
    unsigned len = ((WString*)wstring)->length;
    WString* ws = (WString*)wstring;
    memset(data[33], 0, 32);
    if (len > 0) {
        unsigned i = 0;
        for (;;) {
            unsigned lim = len > 0x20 ? 0x20 : len;
            if (i >= lim) {
                break;
            }
            unsigned short c;
            if (i <= (unsigned)ws->length) {
                const unsigned short* data = ws->capacity >= 8 ? ws->ptr : ws->buf;
                c = data[i];
            } else {
                c = 0;
            }
            int t = tolower((char)c);
            data[33][i] = (char)t;
            ++i;
        }
    }
    *(CResRef*)out = *this;
    return out;
}





