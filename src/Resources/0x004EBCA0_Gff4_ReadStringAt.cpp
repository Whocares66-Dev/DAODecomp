#include "ECBase/ECString.h"

extern wchar_t DAT_00adef14[];

namespace Gff4 {
void* ReadStringAt(void* out, void* base, unsigned int offset);
}

// FUNCTION: 0x004EBCA0
void* Gff4::ReadStringAt(void* out, void* base, unsigned int offset)
{
    volatile int z = 0;
    ECBase::ECString* o = (ECBase::ECString*)out;
    const wchar_t* s;
    if (offset != 0xffffffff) {
        s = (wchar_t*)((char*)base + offset + 4);
    } else {
        s = DAT_00adef14;
    }
    o->ECBase::ECString::ECString(s);
    return out;
}
