#pragma once
#include "Graphics/MaterialArtParameter.h"
#include <windows.h>
namespace Graphics {

class MaterialArtMatrix4x4f : public MaterialArtParameter {
public:
    MaterialArtMatrix4x4f();
    virtual ~MaterialArtMatrix4x4f();
    virtual void GetMemoryFootprint(int* own, int* children);
    virtual int GetType();
    virtual void SetDefault(void* text);
    virtual bool Validate();
    virtual void vf24();
    float matrix[16];
    char pad50[0x10];
};
}

