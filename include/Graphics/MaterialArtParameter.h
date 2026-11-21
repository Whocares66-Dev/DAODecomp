#pragma once

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialArtParameter : public IMemoryFootprint {
public:
    MaterialArtParameter();
    virtual ~MaterialArtParameter() {}
    virtual void GetType() = 0;
    virtual void SetStage(unsigned short stage);
    virtual void SetSamplerName(void* name);
    virtual void SetDefault(void* textureName);
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
    void SetName(void* name);
    void* GetName();

    bool unk4;
    unsigned int nameId;
    bool valid;
};
}
