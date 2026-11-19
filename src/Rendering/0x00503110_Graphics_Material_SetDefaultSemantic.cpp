// Candidate for 0x00503110 Graphics::Material::SetDefaultSemantic. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class Material {
public:
    char pad0[0x18];
    void* unk18;
    bool SetDefaultSemantic(void* semantic);
};
}

// FUNCTION: 0x00503110
bool Graphics::Material::SetDefaultSemantic(void* semantic) {
    unk18 = semantic;
    return true;
}
