namespace Gff4 {
class Block {
public:
    char pad0[0xc];
    unsigned int size;   // +0x0C
    void* buffer;        // +0x10
    static void* __cdecl ReadQuaternion(void* out, void* file, int offset);
    void* ReadQuaternionChecked(void* out, unsigned int offset, int unused);
};
}

// FUNCTION: 0x00697AA0
void* Gff4::Block::ReadQuaternionChecked(void* out, unsigned int offset, int unused)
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
