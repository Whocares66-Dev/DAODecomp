// Candidate for 0x00474E10 Gff4::Block::WriteUint32. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class Block {
public:
    int unk0;
    int unk4;
    unsigned char* data;   // +0x08: indexed by offset, written as an unsigned int
    void WriteUint32(unsigned int offset, unsigned int* value);
};
}

// FUNCTION: 0x00474E10
void Gff4::Block::WriteUint32(unsigned int offset, unsigned int* value)
{
    *(unsigned int*)(this->data + offset) = *value;
}
