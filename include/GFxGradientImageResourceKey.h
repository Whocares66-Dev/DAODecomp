#pragma once
#include "GFxResourceKey/KeyInterface.h"

class GFxGradientImageResourceKey;
struct GFxGradientImageResourceKeyPair {
    GFxGradientImageResourceKey* key;
    int value;
};
class GFxGradientImageResourceValue {
public:
    bool FUN_009CECB0(int value);
};
class GFxGradientImageResourceKey : public GFxResourceKey::KeyInterface {
public:
    virtual ~GFxGradientImageResourceKey();
    virtual void AddRef(void*);
    virtual void Release(void*);
    virtual int vfunction4(int);
    virtual unsigned vfunction5(void* handle);
    virtual unsigned char vfunction6(void* handle, int* pair);
    void FUN_009CE260();
    static void __stdcall FUN_009CED50(GFxGradientImageResourceKey* key);
};

