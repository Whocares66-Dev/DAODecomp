namespace Data {
float __cdecl ReadFloatAtOffset(void* buffer, unsigned int offset);
}

namespace Gff4 {
class Block {
public:
    char pad0[0xc];
    unsigned int size;   // +0x0C
    float ReadFloatAt(unsigned int offset, int unused);
};
}

// FUNCTION: 0x00630AE0
float Gff4::Block::ReadFloatAt(unsigned int offset, int unused)
{
    if (offset + 4 <= this->size) {
        return Data::ReadFloatAtOffset(this, offset);
    }
    return 0.0f;
}
