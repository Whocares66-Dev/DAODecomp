// Candidate for 0x0050F2A0 Graphics::MaterialArtParameter::Validate.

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
    bool valid;           // at +0xC
    bool Validate();
};

}

// FUNCTION: 0x0050F2A0
bool Graphics::MaterialArtParameter::Validate()
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    void* info = names->GetName(this->nameId);
    if (*(int*)((char*)info + 0x14) == 0) {
        this->valid = false;
    }
    return this->valid;
}
