// Candidate for 0x0050F2D0 Graphics::MaterialArtMatrix4x4f::Validate. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {

struct MaterialArtParameter {
    int unk0;
    int unk4;
    int unk8;
    bool Validate();
};

struct MaterialArtMatrix4x4f : MaterialArtParameter {
    bool unkC;
    bool Validate();
};

}

// FUNCTION: 0x0050F2D0
bool Graphics::MaterialArtMatrix4x4f::Validate()
{
    bool result = MaterialArtParameter::Validate();
    unkC = result;
    return result;
}
