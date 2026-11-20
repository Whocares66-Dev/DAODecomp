#include <string.h>
#include <wchar.h>

int __cdecl tolower(int c);

class CResRef {
public:
    int pad0[8];
    char unk20;
    char unk21[0x20];
    void* SetFromWideCString(void* out, unsigned short* name);
};

// FUNCTION: 0x00A2A140
void* CResRef::SetFromWideCString(void* out, unsigned short* name) {
    memset(unk21, 0, 0x20);
    if (name != 0) {
        int len = (int)wcslen((const wchar_t*)name);
        unsigned i = 0;
        do {
            if (i >= (unsigned)len) {
                break;
            }
            unk21[i] = (char)tolower((int)(char)name[i]);
            i++;
        } while (i < 0x20);
    }
    memcpy(out, this, 0x41);
    return out;
}
