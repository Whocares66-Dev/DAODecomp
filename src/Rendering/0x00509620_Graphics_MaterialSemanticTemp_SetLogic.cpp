// Candidate for 0x00509620 Graphics::MaterialSemanticTemp::SetLogic.

namespace Graphics {
class MaterialSemanticTemp {
public:
    char pad0[0x40];
    void* logic;
    void SetLogic(void* child);
};
}

// FUNCTION: 0x00509620
void Graphics::MaterialSemanticTemp::SetLogic(void* child)
{
    if (logic == 0) {
        logic = child;
    }
}
