// Candidate for 0x0050F070 Graphics::MaterialArtParameter::SetName.

namespace Graphics {

class MaterialParameterNames {
public:
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
};

class MaterialArtParameter {
public:
    int unk0;
    int unk4;
    unsigned int nameId;  // at +8
    void SetName(void* name);
};

}

// FUNCTION: 0x0050F070
void Graphics::MaterialArtParameter::SetName(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    this->nameId = names->GetOrAddId(name);
}
