#pragma once
#include "GRefCountBaseImpl.h"
#include "GFxResourceLib.h"
class GFxLoaderImpl : public GRefCountBaseImpl { public: int pad[12]; GFxLoaderImpl(GFxResourceLib*) throw(); int FUN_00915070(char* name, unsigned int flags); };
#include "GFxSharedState.h"
class GFxLoader : public GFxSharedState {
public:
 virtual GFxSharedState* GetSharedImpl() const;
 virtual ~GFxLoader() throw();
 virtual int vfunction6(unsigned int value);
 int CreateMovie(char* name, unsigned int flags);
 GFxLoader(void** a, void** b, void** c) throw();
 GFxLoaderImpl* impl;
 GFxResourceLib* stateBag;
};






