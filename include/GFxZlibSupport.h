#ifndef DAO_ROOT_GFXZLIBSUPPORT_H
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#else
#define DAO_ROOT_GFXZLIBSUPPORT_H
#include "GFxState.h"

#include <new>

class GFxStream;

// Abstract in the game: its constructor (inline in every user) stores no vftable.
class __declspec(novtable) GFxZlibSupportBase : public GFxState { public: GFxZlibSupportBase() : GFxState(State_ZlibSupport) {} };
class GFxZlibSupport : public GFxZlibSupportBase {
public:
    virtual void* vfunction2(int arg);
    virtual void InflateWrapper(GFxStream* pin, unsigned char* pbuffer, unsigned bufferSize);
};
#endif
#endif
