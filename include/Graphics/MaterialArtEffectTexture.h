#pragma once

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
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children) = 0;
};

class MaterialArtParameter : public IMemoryFootprint {
public:
    virtual ~MaterialArtParameter();
    virtual void GetType();
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
    virtual void SetDefault();
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
    bool unk4;
    int unk8;
    bool unkC;
};

class MaterialArtTexture : public MaterialArtParameter {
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
    unsigned short unk10;
    int pad14;
    volatile unsigned char unk18;
    int pad1c[3];
    volatile int unk28;
    volatile int unk2c;
    int unk30;
};
}

namespace Graphics {
class MaterialArtEffectTexture : public Graphics::MaterialArtTexture {
public:
    virtual ~MaterialArtEffectTexture();  // slot 0, 0x00508D30
    virtual void GetMemoryFootprint(unsigned int *bytes, unsigned int *extra);  // override slot 1, matched, 0x00508CF0
    MaterialArtEffectTexture();
    virtual void GetType();
    void SetEffectSource(const void* effectName, const void* resourceName);
    std::wstring effectName;  // +0x34 own, 1 files; also: ? effectName (own, 2 files)
    std::wstring resourceName;  // +0x50 own, 3 files
};
}


