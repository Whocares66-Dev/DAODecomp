namespace Graphics {
class MaterialParameterNames {
public:
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
};

class MaterialArtTexture {
public:
    int pad0;
    bool flag4;
    bool pad5, pad6, pad7;
    int pad8[10];
    unsigned int unk30;
    static int s_invalidId;
    void SetDefault(void* textureName);
};
}

// FUNCTION: 0x0050F0D0
void Graphics::MaterialArtTexture::SetDefault(void* textureName)
{
    if ((int)this->unk30 == Graphics::MaterialArtTexture::s_invalidId) {
        Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
        this->unk30 = names->GetOrAddId(textureName);
        this->flag4 = true;
    }
}
