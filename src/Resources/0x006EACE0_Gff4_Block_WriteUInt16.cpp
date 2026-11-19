// Candidate for 0x006EACE0 Gff4::Block::WriteUInt16. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class Block {
public:
    int unk0;
    int unk4;
    unsigned char* data;   // +0x08: indexed by offset, written as an unsigned short
    void WriteUInt16(unsigned int offset, unsigned short* value);
};
}

// FUNCTION: 0x006EACE0
void Gff4::Block::WriteUInt16(unsigned int offset, unsigned short* value)
{
    *(unsigned short*)(this->data + offset) = *value;
}
