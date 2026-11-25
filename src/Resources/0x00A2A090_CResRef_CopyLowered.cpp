#include "CResRef.h"
int __cdecl tolower(int c);

// FUNCTION: 0x00A2A090
CResRef CResRef::CopyLowered(const ResRef& src) {
    char* p = data + 0x21;
    int off = (const char*)&src - data;
    int n = 0x20;
    do {
        *p = (char)tolower((unsigned char)p[off]);
        ++p;
        --n;
    } while (n != 0);
    return *this;
}