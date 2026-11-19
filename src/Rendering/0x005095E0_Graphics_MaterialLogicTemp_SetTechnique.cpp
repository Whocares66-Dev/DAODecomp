// Candidate for 0x005095E0 Graphics::MaterialLogicTemp::SetTechnique.

namespace Graphics {
class MaterialLogicTemp {
public:
    char pad0[0x3c];
    void* technique;
    void SetTechnique(void* child);
};
}

// FUNCTION: 0x005095E0
void Graphics::MaterialLogicTemp::SetTechnique(void* child)
{
    if (technique == 0) {
        technique = child;
    }
}
