#include "Gff4/BlockRef.h"
namespace Gff4 {

struct Size4 {
    int v;
    Size4(int x) : v(x) {}
    Size4(const Size4& o) : v(o.v) {}
};

class Block {
public:
    unsigned int ReadUint32Checked(unsigned int offset, Size4 unused);
};


}

// FUNCTION: 0x004DB360
unsigned int* Gff4::BlockRef::ReadDword(unsigned int* out)
{
    unsigned int v = block->ReadUint32Checked(unk4, Size4(4));
    *out = v;
    return out;
}
