#pragma once
#include <windows.h>
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
class MaterialArtParameter : public IMemoryFootprint {
public:
    MaterialArtParameter();
    virtual ~MaterialArtParameter() {}
    virtual int GetType();
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
    virtual void SetDefault(void* text);
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
    bool unk4;
    int unk8;
    bool unkC;
};
class MaterialArtMatrix4x4f : public MaterialArtParameter {
public:
    MaterialArtMatrix4x4f();
    virtual ~MaterialArtMatrix4x4f();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual int GetType();
    virtual void SetDefault(void* text);
    virtual bool Validate();
    virtual void vf24();
    float matrix[16];
    char pad50[0x10];
};
}

