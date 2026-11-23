#pragma once
#include "GFxResourceKey/KeyInterface.h"
class GFxMovieDefImplKeyInterface : public GFxResourceKey::KeyInterface {
public:
    virtual ~GFxMovieDefImplKeyInterface();
    virtual void AddRef(void*);
    virtual void Release(void*);
    virtual int vfunction4(int);
    virtual unsigned vfunction5(void* handle);
    virtual unsigned char vfunction6(void* handle, int* pair);
    char FUN_00917E00(int b);
};
