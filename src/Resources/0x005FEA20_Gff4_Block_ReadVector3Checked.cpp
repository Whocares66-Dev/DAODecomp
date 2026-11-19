namespace Gff4 {
class Block {
public:
    char pad0[0xc];
    unsigned int size;   // +0x0C
    void* buffer;        // +0x10
    void* ReadVector3Checked(void* out, unsigned int offset, unsigned int unused);
};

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
