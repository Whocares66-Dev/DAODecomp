#pragma once
#include "Graphics/MaterialArtParameter.h"
namespace Graphics {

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
