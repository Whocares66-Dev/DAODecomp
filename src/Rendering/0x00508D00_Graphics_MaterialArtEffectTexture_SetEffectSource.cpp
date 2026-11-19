namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
    int raw[7];
};
}

namespace Graphics {
class MaterialArtEffectTexture {
public:
    void SetEffectSource(const void* effectName, const void* resourceName);
private:
    int pad0[13];
    std::wstring effectName;
    std::wstring resourceName;
};
}

// FUNCTION: 0x00508D00
void Graphics::MaterialArtEffectTexture::SetEffectSource(const void* effectName, const void* resourceName)
{
    this->effectName = *(const std::wstring*)effectName;
    this->resourceName = *(const std::wstring*)resourceName;
}
