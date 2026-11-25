#include <string.h>

int __cdecl tolower(int c);

#pragma pack(push, 1)
class CResRef {
public:
    int pad0[8];
    char unk20;
    char unk21[0x20];
    void* SetFromCString(void* out, char* name);
};
#pragma pack(pop)

// FUNCTION: 0x00A2A0D0
void* CResRef::SetFromCString(void* out, char* name) {
    memset(unk21, 0, 0x20);
    if (name != 0) {
        unsigned i = 0;
        do {
            if (name[i] == 0) {
                break;
            }
            int c = tolower((int)name[i]);
            unk21[i] = (char)c;
            ++i;
        } while (i < 0x20);
    }
    *(CResRef*)out = *this;
    return out;
}
