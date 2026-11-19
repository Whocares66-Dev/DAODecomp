// Candidate for 0x00507260 Graphics::MaterialLogicBlock::SetTechnique.

namespace Graphics {
class MaterialLogicBlock {
public:
    char pad0[0x14];
    void* technique14;
    void SetTechnique(void* technique);
};
}

// FUNCTION: 0x00507260
void Graphics::MaterialLogicBlock::SetTechnique(void* technique)
{
    if (technique14 == 0) {
        technique14 = technique;
    }
}
