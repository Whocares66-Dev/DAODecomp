// Candidate for 0x00642DF0 Gff4::Block::WriteUInt64.

namespace Gff4 {
class Block {
public:
    int unk0;
    int unk4;
    unsigned char* data;   // +0x08
    void WriteUInt64(unsigned int offset, unsigned long long* value);
};
}

// FUNCTION: 0x00642DF0
void Gff4::Block::WriteUInt64(unsigned int offset, unsigned long long* value)
{
    *(unsigned long long*)(this->data + offset) = *value;
}
