#pragma once
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
struct GFxFontResource;
struct Listener { virtual void v0(); virtual void Notify(GFxFontResource*); };
struct ListenerArray { Listener** data; unsigned size; };
struct Owner { virtual void v0(); virtual void v1(); virtual void Release(void*); };
struct Fn { void* pad[1]; void (__fastcall *fn)(void*, int); };
struct Ref { int pad[2]; Fn* tbl; };
struct RefOps { void (__thiscall *add)(void*); void (__fastcall *release)(void*, int); };
struct Font { virtual void f0(); virtual Font* f1(); int unk4; RefOps* unk8; };
struct GFxFont;
struct RefVtable { void (__thiscall *add)(GFxFont*); void (__fastcall *release)(GFxFont*, int); };
struct GFxFont { virtual void vf0(); virtual GFxFont* vf1(); int unk4; RefVtable* unk8; };
struct ResourceHandleOps { virtual void vf0(); virtual void AddRef(int); virtual void Release(int); };
struct ResourceHandle { ResourceHandleOps* ops; int value; };
class GNewOverrideBase {};
class GFxResource : public GNewOverrideBase { public: virtual ~GFxResource() throw() {} virtual void vfunction2(void** __restrict); virtual void vf08(); int refCount; volatile int unk8; __forceinline GFxResource() { refCount=1; unk8=0; } };
template<class T> struct GPtr { T* pObject; __forceinline GPtr() { (T* volatile&)pObject=0; } };
class GFxFontResource : public GFxResource {
public:
    ~GFxFontResource() throw();
    virtual void vfunction2(void** __restrict out);
    virtual void vf08();
    GFxFontResource(Font* volatile, int);
    GFxFontResource(GFxFont*, ResourceHandle*) throw();
    GFxFontResource* vfunction1(unsigned char flags);
    __declspec(nothrow) __forceinline void SetFonts(Font* font) {
        if (font) font->unk8->add(font);
        Font* old = (Font* volatile&)unkC.pObject; if (old) old->unk8->release(old, 0);
        (Font* volatile&)unkC.pObject = font;
        Font* other; if (font) other = font->f1(); else other = 0;
        _ReadWriteBarrier();
        if (other) other->unk8->add(other);
        Font* old10=(Font* volatile&)unk10; if(old10) old10->unk8->release(old10,0);
        (Font* volatile&)unk10 = other;
    }
    GPtr<GFxFont> unkC;
    GFxFont* unk10;
    int unk14;
    ResourceHandle unk18;
    char unk20;
    union { int unk24; ListenerArray* arr; Listener* one; };
    short unk28, unk2A;
};




