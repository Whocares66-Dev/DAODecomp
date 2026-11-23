#pragma once
#include "GFxResourceKey/KeyInterface.h"
class GFxImageFileKeyInterface : public GFxResourceKey::KeyInterface {
public:
    virtual ~GFxImageFileKeyInterface() {}
    virtual void AddRef(void*);
    virtual void Release(void*);
    virtual int vfunction4(int);
    virtual unsigned vfunction5(void* handle);
    virtual unsigned char vfunction6(void* handle, int* pair);
    static int __stdcall vfunction7(void* p);
};
