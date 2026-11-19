namespace Graphics {
class Texture {
public:
    void BindToStage(unsigned int stage, void* driver);
};

class MaterialTextureParam {
public:
    int pad0[9];
    Texture* unk24;
    unsigned short unk28;
    bool Apply(void* vs, void* ps, void* unknown, void* driver);
};
}

// FUNCTION: 0x0050F7E0
bool Graphics::MaterialTextureParam::Apply(void* vs, void* ps, void* unknown, void* driver)
{
    if (unk24 != 0) {
        unk24->BindToStage(unk28, driver);
        return true;
    }
    return false;
}
