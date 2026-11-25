#pragma once
// Graphics::TemplateShaderParamRef<T>: a TemplateShaderParam that reads its value through a pointer (+0x30) instead of
// holding it; 0x34 bytes (Create: operator new 0x34, then the base constructor, the vftable, [+0x30] = 0).
// Instances: float (vftable 0x00AF5238, Create 0x005104B0), Math::Vector4f (0x00AF526C, Create 0x00510530).
// Twelve slots: the base's eleven, slot 7 overridden, slot 11 new.
#include "Graphics/TemplateShaderParam.h"

namespace Graphics {
template<class T> class TemplateShaderParamRef : public TemplateShaderParam<T> {
public:
    static void* Create(const void* name);  // 0x005104B0 (float)

    virtual ~TemplateShaderParamRef();  // 0x00510450 (float)
    virtual void GetMemoryFootprint(int* bytes, int* other);  // 0x005103C0 (float)
    virtual void vf1C();  // slot 7
    virtual void vf2C();  // slot 11

    char pad_0024[0xC];  // +0x24 unproven (the float instance: the value part of the base is 0x30 bytes in all)
    T* ref;  // +0x30
};
}
typedef char TemplateShaderParamRef_float_size[sizeof(Graphics::TemplateShaderParamRef<float>) == 0x34 ? 1 : -1];
