// Candidate for 0x0050F100 Graphics::MaterialArtTexture::GetDefaultName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialParameterNames {
public:
    static MaterialParameterNames* Get();
    void* GetName(unsigned int id);
};

class MaterialArtTexture {
public:
    int pad0[12];
    unsigned int unk30;
    void* GetDefaultName();
};
}

// FUNCTION: 0x0050F100
void* Graphics::MaterialArtTexture::GetDefaultName()
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    return names->GetName(this->unk30);
}
