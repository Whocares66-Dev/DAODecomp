#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    wstring();
};
}

namespace Gff4 {

void* __cdecl ReadChildString(void* out, void* block, unsigned int offset);
}

namespace StringTable {
void* __cdecl GetStringAtOffset(void* out, void* blob, int offset);
}

// FUNCTION: 0x004753C0
void* __cdecl Gff4::ReadChildString(void* out, void* block, unsigned int offset)
{
    Gff4::Block* volatile local = 0;
    local = 0;
    Gff4::Block* b = (Gff4::Block*)block;
    if (b->FindChild(offset, (Gff4::Block**)&local)) {
        StringTable::GetStringAtOffset(out, local, 0);
        return out;
    }
    ((std::wstring*)out)->std::wstring::wstring();
    return out;
}
