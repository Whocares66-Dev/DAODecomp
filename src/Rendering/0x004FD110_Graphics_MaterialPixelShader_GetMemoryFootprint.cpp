// Candidate for 0x004FD110 Graphics::MaterialPixelShader::GetMemoryFootprint.

class Stub {
public:
    unsigned int GetVectorByteSize_0x8();
};

namespace Graphics {
class MaterialPixelShader {
public:
    void GetMemoryFootprint(unsigned int* total, unsigned int* video);
private:
    char pad0[0x18];
    unsigned int unk18;
    int pad1C[5];
    int* unk30;
    int pad34;
    unsigned int unk38;
};
}

// FUNCTION: 0x004FD110
void Graphics::MaterialPixelShader::GetMemoryFootprint(unsigned int* total, unsigned int* video)
{
    *total = 0;
    *video = 0;
    Stub* s = (Stub*)((char*)this + 0x30 + unk30[1]);
    *total += s->GetVectorByteSize_0x8() + 0x74;
    unsigned int t = *total + unk18 * 2;
    *total = t;
    *total = unk38 + t;
    *video += unk38;
}
