#include <string.h>
int __cdecl tolower(int c);

#pragma pack(push, 1)
class CResRef {
public:
    int pad0[8];
    char unk20;
    char unk21[0x20];
    void* CopyLowered(void* out, void* src);
};
#pragma pack(pop)

// FUNCTION: 0x00A2A090
void* CResRef::CopyLowered(void* out, void* src) {
    char* p = unk21;
    int off = (char*)src - (char*)this;
    int n = 0x20;
    do {
        *p = (char)tolower((unsigned char)p[off]);
        ++p;
        --n;
    } while (n != 0);
    return memcpy(out, this, 0x41);
}
