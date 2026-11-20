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
class CResRef {
public:
    int pad0[8];
    char unk20;
    char unk21[0x20];
    void* SetFromWString(void* out, void* wstring);
};
#pragma pack(pop)

// FUNCTION: 0x00A2A220
void* CResRef::SetFromWString(void* out, void* wstring) {
    unsigned len = ((WString*)wstring)->length;
    WString* ws = (WString*)wstring;
    memset(unk21, 0, 32);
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
            unk21[i] = (char)t;
            ++i;
        }
    }
    *(CResRef*)out = *this;
    return out;
}





