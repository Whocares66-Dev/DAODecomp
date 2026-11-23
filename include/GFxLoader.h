#pragma once
#include "GRefCountBaseImpl.h"
#include "GFxResourceLib.h"
namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GFxLoaderImpl : public GRefCountBaseImpl { public: int pad[12]; GFxLoaderImpl(GFxResourceLib*) throw(); };
class GFxFileConstants { public: int FUN_00915070(char* name, unsigned int flags); };
class GFxSharedState : public GFxFileConstants {
public:
 virtual void vf00();
 virtual ~GFxSharedState() throw() {}
 virtual void FUN_0090C2C0(int, void*);
 virtual void vf0C(); virtual void vf10();
 GFxLoaderImpl* impl; GFxResourceLib* stateBag;
};
class GFxLoader : public GFxSharedState {
public:
 virtual void vf00();
 virtual ~GFxLoader() throw();
 virtual int vfunction6(unsigned int value);
 int CreateMovie(char* name, unsigned int flags);
 GFxLoader(void** a, void** b, void** c) throw();
};






