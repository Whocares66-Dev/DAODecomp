#include <xmmintrin.h>

namespace Gff4 {
class Block {
public:
    int unk0;
    int unk4;
    unsigned char* data;   // +0x08
    void WriteVector4AlignedAt(unsigned int offset, __m128* source);
};
}

// FUNCTION: 0x005FE3E0
void Gff4::Block::WriteVector4AlignedAt(unsigned int offset, __m128* source)
{
    *(__m128*)(this->data + offset) = *source;
}
