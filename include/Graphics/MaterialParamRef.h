#pragma once
#include "Graphics/MaterialParam.h"

namespace Graphics
{
class MaterialParamRef : public Graphics::MaterialParam
{
  public:
    virtual bool Apply(void *vs, void *ps, void *unknown,
                       void *driver); // override slot 5, matched, 0x0050F910
    virtual int vf18();               /* override slot 6, not yet matched */
    virtual void SetValue(const void *data, unsigned size,
                          void *block); // override slot 8, matched, 0x00510000
    MaterialParamRef(const void *name);
    static void *Create(const void *name);
    // Preserve the field names used by callers of the former base declaration.
    __forceinline unsigned short &GetUnk12()
    {
        return s12;
    }
    __forceinline unsigned short &GetUnk14()
    {
        return s14;
    }
    __forceinline unsigned short &GetUnk18()
    {
        return s18;
    }
    __forceinline unsigned short &GetUnk1A()
    {
        return s1A;
    }
    __declspec(property(get = GetUnk12)) unsigned short unk12;
    __declspec(property(get = GetUnk14)) unsigned short unk14;
    __declspec(property(get = GetUnk18)) unsigned short unk18;
    __declspec(property(get = GetUnk1A)) unsigned short unk1A;
    unsigned size;    // +0x24 own, 5 files [width from tsv]
    const void *data; // +0x28 own, 5 files; also: void* data (structs.csv, 1 files)
};
} // namespace Graphics
