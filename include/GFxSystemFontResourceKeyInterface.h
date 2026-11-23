#pragma once
#include "GFxResourceKey/KeyInterface.h"

struct WrappedResourceKey { int pad; int FUN_0095EAF0(int value); };

class GFxSystemFontResourceKeyInterface : public GFxResourceKey::KeyInterface {
public:
    virtual ~GFxSystemFontResourceKeyInterface();
    virtual void AddRef(void*);
    virtual void Release(void*);
    virtual int vfunction4(int);
    virtual unsigned vfunction5(void* handle);
    virtual unsigned char vfunction6(void* handle, int* pair);
};
