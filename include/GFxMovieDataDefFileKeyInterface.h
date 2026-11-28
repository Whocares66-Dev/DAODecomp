#pragma once
#include "GFxResourceKey/KeyInterface.h"
struct Holder;
struct KeyBits
{
    unsigned sizeAndFlags;
    unsigned pad[2];
    __forceinline unsigned Size() const
    {
        return sizeAndFlags & 0x7fffffff;
    }
    __forceinline const char *Data() const
    {
        return (const char *)(this + 1);
    }
};
struct KeyData
{
    int pad[4];
    KeyBits *bits;
    unsigned x14, x18, x1c, x20, x24;
};
class GFxMovieDataDefFileKeyInterface : public GFxResourceKey::KeyInterface
{
  public:
    virtual ~GFxMovieDataDefFileKeyInterface()
    {
    }
    virtual void AddRef(GFxResourceKey::KeyHandle hdata);
    virtual void Release(GFxResourceKey::KeyHandle hdata);
    virtual GFxResourceKey::KeyType GetKeyType(GFxResourceKey::KeyHandle hdata) const;
    virtual size_t GetHashCode(GFxResourceKey::KeyHandle hdata) const;
    virtual bool KeyEquals(GFxResourceKey::KeyHandle hdata, const GFxResourceKey &other);
    virtual const char *GetFileURL(GFxResourceKey::KeyHandle hdata) const;
    bool FUN_00917A20(int param_2);
};
