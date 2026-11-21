#pragma once
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0;
};
class MaterialArtParameter : public IMemoryFootprint {
public:
    MaterialArtParameter();
    virtual int GetType() = 0;
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
    virtual void SetDefault(void* text);
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
    bool flag4;
    int name;
    bool valid;
};
class MaterialArtFloat : public MaterialArtParameter {
public:
    MaterialArtFloat();
    virtual ~MaterialArtFloat();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual int GetType();
    virtual void SetDefault(void* text);
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
    virtual void vf24();
    virtual float GetMax();
    virtual void vf2C();
    float unk10;
    union { float unk14; float min; };
    float unk18;
};
}
