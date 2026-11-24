#include <intrin.h>
#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring() throw();
};
}

namespace Gff4 {



class GenericRef {
public:
    Block *block;
    unsigned int offset;
    void *GetWideString(void *outWString);
};

}

namespace StringTable { void *__cdecl GetStringAtOffset(void *out, void *blob, int offset); }

// FUNCTION: 0x00702560
void *Gff4::GenericRef::GetWideString(void *outWString)
{
    int result = 0;
    Gff4::Block* volatile local = 0;
    _ReadWriteBarrier();
    
    if (block->FindChild(offset + 4, (Gff4::Block**)&(local = 0))) {
        StringTable::GetStringAtOffset(outWString, local, result);
        return outWString;
    }
    ((std::wstring *)outWString)->std::wstring::wstring();
    return outWString;
}




