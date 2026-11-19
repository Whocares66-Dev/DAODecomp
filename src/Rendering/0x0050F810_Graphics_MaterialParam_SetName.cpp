namespace Graphics {

class MaterialParameterNames {
public:
    static void* Get();
    unsigned int GetOrAddId(void* name);
};

class MaterialParam {
public:
    int unk0;
    unsigned int nameId;  // at +4
    void SetName(void* name);
};

}

// FUNCTION: 0x0050F810
void Graphics::MaterialParam::SetName(void* name)
{
    void* names = Graphics::MaterialParameterNames::Get();
    nameId = ((Graphics::MaterialParameterNames*)names)->GetOrAddId(name);
}
