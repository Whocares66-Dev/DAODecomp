namespace Graphics {
class MaterialTextureParam {
public:
    int pad0[9];
    void* unk24;
    unsigned short unk28;
    int pad1[7];
    MaterialTextureParam(unsigned short stage, void* name, void* samplerName, int usage);
    static MaterialTextureParam* Create(void* name, void* samplerName, unsigned short stage);
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x00510660
Graphics::MaterialTextureParam* Graphics::MaterialTextureParam::Create(void* name, void* samplerName, unsigned short stage)
{
    return new MaterialTextureParam(stage, name, samplerName, 0);
}
