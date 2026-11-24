#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


void __cdecl CopyVector3(void* out, void* file, unsigned int offset);
}

// FUNCTION: 0x005FEA20
void* Gff4::Block::ReadVector3Checked(void* out, unsigned int offset, unsigned int unused)
{
    if (offset + 0x10 <= this->size) {
        CopyVector3(out, this, offset);
        return out;
    }
    float* f = (float*)out;
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    return out;
}
