// Candidate for 0x0050F830 Graphics::MaterialParam::GetName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {

class MaterialParameterNames {
public:
    static void* Get();
    void* GetName(unsigned int id);
};

class MaterialParam {
public:
    int unk0;
    unsigned int nameId;  // at +4
    void* GetName();
};

}

// FUNCTION: 0x0050F830
void* Graphics::MaterialParam::GetName()
{
    void* names = Graphics::MaterialParameterNames::Get();
    return ((Graphics::MaterialParameterNames*)names)->GetName(nameId);
}
