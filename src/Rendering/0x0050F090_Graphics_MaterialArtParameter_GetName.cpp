// Candidate for 0x0050F090 Graphics::MaterialArtParameter::GetName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {

class MaterialParameterNames {
public:
    static MaterialParameterNames* Get();
    void* GetName(unsigned int id);
};

class MaterialArtParameter {
public:
    int unk0;
    int unk4;
    unsigned int nameId;  // at +8
    void* GetName();
};

}

// FUNCTION: 0x0050F090
void* Graphics::MaterialArtParameter::GetName()
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    return names->GetName(this->nameId);
}
