#include "ECBase/ECString.h"

class StringTable {
public:
    char pad0[8];
    unsigned char* data;
    static void* GetStringAtOffset(void* out, void* blob, int offset);
};

// FUNCTION: 0x00474240
void* __cdecl StringTable::GetStringAtOffset(void* out, void* blob, int offset)
{
    volatile int z = 0;
    const wchar_t* s;
    if (offset != -1)
        s = (const wchar_t*)(*(int*)((char*)blob + 8) + 4 + offset);
    else
        s = L"";
    ((ECBase::ECString*)out)->ECBase::ECString::ECString(s);
    return out;
}
