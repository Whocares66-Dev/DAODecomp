#pragma once
#include "GFxResourceKey/KeyInterface.h"
#include "GRefCountBase.h"
#include "GRefCountImpl.h"
class GImageInfoBase : public GRefCountBase<GImageInfoBase> {};
template<class T> struct GPtr {
    T* pObject;
    __forceinline GPtr() { static_cast<T* volatile&>(pObject) = 0; }
};
#include "GFxResource.h"
struct Image;
struct ImageVTable {
    void (__thiscall *AddRef)(Image*);
    void (__fastcall *Release)(Image*, int);
};
struct Image { int unk0, unk4; ImageVTable* vtable; };
class GFxImageResource : public GFxResource {
public:
    GPtr<GImageInfoBase> image;
    union { GFxResourceKey key; struct { int unk10, unk14; }; };
    union { volatile unsigned unk18; unsigned int field18; };
    virtual ~GFxImageResource() throw();
    GFxImageResource(Image*, int) throw();
    GFxImageResource(GImageInfoBase*, const GFxResourceKey&, unsigned) throw();
    unsigned int GetWidth();
    unsigned int GetHeight();
    GFxResourceKey GetPair();
    unsigned int vfunction3() { return vf08(); }
    virtual void vfunction2(void*);
    virtual int vf08();
};




