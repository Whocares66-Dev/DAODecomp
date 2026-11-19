// Candidate for 0x00505EC0 Graphics::MaterialEffectPass::Load. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {

class MaterialEffectPass {
public:
    bool AddAllStages();
    void Load();
private:
    int pad0[25];        // 0x00..0x63
    bool field_0x64;     // 0x64
};

}

// FUNCTION: 0x00505EC0
void Graphics::MaterialEffectPass::Load()
{
    field_0x64 = AddAllStages();
}
