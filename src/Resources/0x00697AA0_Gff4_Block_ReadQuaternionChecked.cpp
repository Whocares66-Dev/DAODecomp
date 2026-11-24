#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

}

// FUNCTION: 0x00697AA0
void* Gff4::Block::ReadQuaternionChecked(void* out, unsigned int offset, TypeWord typeWord)
{
    if (offset + 0x10 <= this->size) {
        ReadQuaternion(out, this, offset);
        return out;
    }
    float* f = (float*)out;
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 1.0f;
    return out;
}
