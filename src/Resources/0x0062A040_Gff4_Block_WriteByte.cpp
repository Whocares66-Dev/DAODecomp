// Candidate for 0x0062A040 Gff4::Block::WriteByte. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class Block {
public:
    int unk0;
    int unk4;
    unsigned char* data;   // +0x08
    void WriteByte(unsigned int offset, unsigned char* value);
};
}

// FUNCTION: 0x0062A040
void Gff4::Block::WriteByte(unsigned int offset, unsigned char* value)
{
    data[offset] = *value;
}
