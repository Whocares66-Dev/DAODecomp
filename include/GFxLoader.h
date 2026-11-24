#pragma once
#include "GRefCountBaseImpl.h"
#include "GFxResourceLib.h"
class GFxLoaderImpl : public GRefCountBaseImpl { public: int pad[12]; GFxLoaderImpl(GFxResourceLib*) throw(); };
#include "GFxSharedState.h"
class GFxLoader : public GFxSharedState {
public:
 virtual void vf00();
 virtual ~GFxLoader() throw();
 virtual int vfunction6(unsigned int value);
 int CreateMovie(char* name, unsigned int flags);
 GFxLoader(void** a, void** b, void** c) throw();
};






