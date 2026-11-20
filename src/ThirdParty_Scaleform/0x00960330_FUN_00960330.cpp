#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct GFxFont;
struct RefVtable { void (__thiscall *add)(GFxFont*); void (__fastcall *release)(GFxFont*, int); };
struct GFxFont { virtual void vf0(); virtual GFxFont* vf1(); int unk4; RefVtable* unk8; };
struct ResourceHandleOps { virtual void vf0(); virtual void AddRef(int); virtual void Release(int); };
struct ResourceHandle { ResourceHandleOps* ops; int value; };
struct GFxResource { virtual ~GFxResource() throw(); int refCount; volatile int unk8; __forceinline GFxResource() { refCount=1; unk8=0; } };
template<class T> struct GPtr { T* pObject; __forceinline GPtr() { (T* volatile&)pObject=0; } };
struct GFxFontResource : GFxResource {
 GPtr<GFxFont> unkC; GFxFont* unk10; int unk14; ResourceHandle unk18; char unk20; int unk24; short unk28, unk2A;
 GFxFontResource(GFxFont*, ResourceHandle*) throw();
};
// Initializes a font resource and retains its font and resource handle.
// FUNCTION: 0x00960330
GFxFontResource::GFxFontResource(GFxFont* volatile input, ResourceHandle* handle) throw() {  GFxFont* font=input; unk10=0; unk14=0;
 unk18.ops=0; unk18.value=0;
 if (font) font->unk8->add(font);
 if (unkC.pObject) unkC.pObject->unk8->release(unkC.pObject,0);
 unkC.pObject=font;
 font = font ? font->vf1() : 0; _ReadWriteBarrier(); GFxFont* other = font;
 if (other) other->unk8->add(other);
 if (unk10) unk10->unk8->release(unk10,0);
 unk10=other;
 unk20=0; unk24=0;
 if (handle->ops) handle->ops->AddRef(handle->value);
 if (unk18.ops) unk18.ops->Release(unk18.value);
 unk18=*handle; _ReadWriteBarrier();
 unk28=0; unk2A=0;
}







