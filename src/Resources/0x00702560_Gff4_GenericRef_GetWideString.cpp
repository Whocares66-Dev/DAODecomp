#include <intrin.h>
namespace std {
class wstring {
public:
    wstring() throw();
};
}

namespace Gff4 {

class Block {
public:
    bool FindChild(unsigned int offset, void **child);
};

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
    void *volatile local = 0;
    _ReadWriteBarrier();
    
    if (block->FindChild(offset + 4, (void **)&(local = 0))) {
        StringTable::GetStringAtOffset(outWString, local, result);
        return outWString;
    }
    ((std::wstring *)outWString)->std::wstring::wstring();
    return outWString;
}




