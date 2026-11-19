// Candidate for 0x00695470 Gff4::Block::WriteVector4At.

namespace Gff4 {
class Block {
public:
    int unk0;
    int unk4;
    unsigned char* data;   // +0x08
    unsigned int size;     // +0x0C
    void WriteVector4At(unsigned int offset, float* q);
};
}

// FUNCTION: 0x00695470
void Gff4::Block::WriteVector4At(unsigned int offset, float* q)
{
    float* p = (float*)(this->data + offset);
    p[0] = q[0];
    p[1] = q[1];
    p[2] = q[2];
    p[3] = q[3];
}
