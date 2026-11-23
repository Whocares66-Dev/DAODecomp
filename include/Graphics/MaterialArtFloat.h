#pragma once
#include "Graphics/IMemoryFootprint.h"
namespace Graphics {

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
    virtual void GetMemoryFootprint(int* own, int* children);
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
