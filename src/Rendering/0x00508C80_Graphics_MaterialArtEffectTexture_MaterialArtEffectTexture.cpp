namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    int raw[7];
};
}

namespace Graphics {
class MaterialArtTexture {
public:
    MaterialArtTexture();
    virtual ~MaterialArtTexture();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void GetType();
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
    virtual void SetDefault();
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
    virtual bool HasSameStage(void* other);
private:
    int padB[12];
};

class MaterialArtEffectTexture : public MaterialArtTexture {
public:
    MaterialArtEffectTexture();
    virtual ~MaterialArtEffectTexture();
    virtual void GetMemoryFootprint(unsigned int* bytes, unsigned int* extra);
    virtual void GetType();
    void SetEffectSource(const void* effectName, const void* resourceName);
private:
    std::wstring effectName;
    std::wstring resourceName;
};
}

// FUNCTION: 0x00508C80
Graphics::MaterialArtEffectTexture::~MaterialArtEffectTexture()
{
}
