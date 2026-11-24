#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring();
};
}

namespace Gff4 {


void* __cdecl ReadChildString(void* out, void* block, unsigned int offset);
}

// FUNCTION: 0x004784F0
void* Gff4::Block::ReadStringChecked(void* out, unsigned int offset, TypeWord typeWord)
{
    volatile int result = 0;
    if (offset + 4 <= this->size) {
        ReadChildString(out, this, offset);
        return out;
    }
    ((std::wstring*)out)->std::wstring::wstring();
    return out;
}
