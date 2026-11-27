#pragma once
#include "Graphics/MaterialParam.h"

namespace Graphics {
// A material parameter holding one value of type T (float, Math::Vector4f, Math::Color4f,
// Math::Matrix4x4f). Vftables 0x00AF50E8 (float), 0x00AF5118 (Matrix4x4f), 0x00AF5148
// (Vector4f), 0x00AF5178 (Color4f): eleven slots, those below overridden.
template<class T> class TemplateShaderParam : public MaterialParam {
public:
    static MaterialParam* Create(const void* source);  // 0x005100B0 (float) ...

    virtual ~TemplateShaderParam();                                        // slot 0
    virtual void GetMemoryFootprint(int* own, int* children);              // slot 1
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);   // slot 5, 0x00510020 (one body for all T)
    virtual int vf18();                                                    // slot 6: a type number (1 float, 2 Vector4f, 4 Color4f, 5 Matrix4x4f)
    virtual void SetValue(const void* data, unsigned int size, void* block);  // slot 8
    virtual void vf24();                                                   // slot 9: the value's address
    virtual unsigned int GetValueSize();                                   // slot 10: sizeof(T)
};
}
