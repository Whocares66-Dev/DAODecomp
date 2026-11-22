#define GRefCountBaseImpl GFxLoaderRefCountBaseImpl
#define GRefCountBase GFxLoaderRefCountBase
#include "../../include/GFxLoader.h"
#undef GRefCountBase
#undef GRefCountBaseImpl
template<class T> class __declspec(novtable) GRefCountBase;
#include "GFxState.h"  // verified class header (tools/adopt.py)

unsigned char FUN_0090C340(unsigned int value, unsigned int* outValue);



namespace GMemory {
void* __stdcall Alloc(unsigned int);
}

__forceinline GFxState::GFxState(int stateType) { unk10=stateType; SetRefCountMode(1); }

class GFxParseControl : public GFxState { public: int unk14; static void* operator new(unsigned int n) { return GFxLoaderRefCountBaseImpl::operator new(n); } __forceinline GFxParseControl() throw() : GFxState(13) { unk14=0; } };

// From src/ThirdParty_Scaleform/0x0090C400_GFxLoader_GFxLoader.cpp
// FUNCTION: 0x0090C400
GFxLoader::~GFxLoader() throw() {
    typedef void (__fastcall *Release)(void*, int) throw();
    if (impl) ((Release**)impl)[2][1](impl, 0);
    if (stateBag) ((Release**)stateBag)[2][1](stateBag, 0);
}

// From src/ThirdParty_Scaleform/0x0090C440_FUN_0090C440.cpp
// FUNCTION: 0x0090C440 GFxLoader::vfunction6
int GFxLoader::vfunction6(unsigned int value)
{
    if (impl != 0)
        return FUN_0090C340(value, &value);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090C470_GFxLoader_CreateMovie.cpp
// FUNCTION: 0x0090C470
int GFxLoader::CreateMovie(char* name, unsigned int flags) {
    if (name != 0 && *name != 0 && impl != 0)
        return ((GFxFileConstants*)impl)->FUN_00915070(name, flags);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090C7A0_GFxLoader_GFxLoader.cpp
// FUNCTION: 0x0090C7A0
GFxLoader::GFxLoader(void** a, void** b, void** c) throw() {
 stateBag = new GFxResourceLib;
 impl = new GFxImageCreator(stateBag);
 if (impl) {
  ((void (__thiscall ***)(void*, int, void*))this)[0][2](this, 10, *a);
  GFxParseControl* p = new GFxParseControl;
  ((void (__thiscall ***)(void*, int, void*))this)[0][2](this, 13, p);
  if (p) { typedef void (__fastcall *Release)(void*, int); ((Release**)p)[2][1](p, 0); }
  ((void (__thiscall ***)(void*, int, void*))this)[0][2](this, 29, *b);
  ((void (__thiscall ***)(void*, int, void*))this)[0][2](this, 28, *c);
 }
}

// FUNCTION: 0x0090C320 GFxSharedState::`scalar deleting destructor'
