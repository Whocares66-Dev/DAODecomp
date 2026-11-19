// Candidate for 0x00505F00 Graphics::MaterialParameterBlock::Allocate.

namespace Graphics {

class MaterialPass {
public:
    static unsigned int __cdecl AllocParameterBytes(unsigned int bytes);
};

class MaterialParameterBlock {
public:
    int pad0[4];
    unsigned int unk10;
    void Allocate(unsigned int registers);
};

}

// FUNCTION: 0x00505F00
void Graphics::MaterialParameterBlock::Allocate(unsigned int registers)
{
    unk10 = MaterialPass::AllocParameterBytes(registers << 4);
}
