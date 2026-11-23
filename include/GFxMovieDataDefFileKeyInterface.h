#pragma once
#include "GFxResourceKey/KeyInterface.h"
struct Holder;
struct KeyBits {
    unsigned sizeAndFlags; unsigned pad[2];
    __forceinline unsigned Size() const { return sizeAndFlags & 0x7fffffff; }
    __forceinline const char* Data() const { return (const char*)(this + 1); }
};
struct KeyData { int pad[4]; KeyBits* bits; unsigned x14, x18, x1c, x20, x24; };
class GFxMovieDataDefFileKeyInterface : public GFxResourceKey::KeyInterface {
public:
    virtual ~GFxMovieDataDefFileKeyInterface() {}
    virtual void AddRef(void*);
    virtual void Release(void*);
    virtual int vfunction4(int);
    virtual unsigned vfunction5(void* handle);
    virtual unsigned char vfunction6(void* handle, int* pair);
    static int __stdcall FUN_00917A10(Holder* p);
    unsigned int FUN_00917A20(int param_2);
};

