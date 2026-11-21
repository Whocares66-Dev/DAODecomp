#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned); }
inline void* operator new(unsigned, void* p) { return p; }
struct GFxFont;
struct RefVtable { void* add; void (__fastcall *release)(GFxFont*, int); };
struct GFxFont { virtual void vf0(); virtual GFxFont* vf1(int, unsigned); int unk4; RefVtable* unk8; };
struct ResourceHandleOps { virtual void vf0(); virtual void AddRef(int); virtual void Release(int); };
struct ResourceHandle { ResourceHandleOps* ops; int value; };

struct GFxResource { void Release(); int unk0, unk4; RefVtable* unk8; };
struct GFxFontResource : GRefCountBaseImpl { GFxFontResource(GFxFont*, ResourceHandle*) throw(); };
struct Owner { void FUN_0090BCE0(const char*); void FUN_0090BC40(GRefCountBaseImpl*); };
struct State { int state; Owner* owner; };
struct FUN_0090BE50_Class { int FUN_0090BE50(State*, ResourceHandle*); };

ResourceHandle* FUN_0095EBD0(ResourceHandle*, int, unsigned, GFxFont*);
GRefCountBaseImpl* __fastcall FUN_0090B860(int*);
// Resolves or creates a font resource for the supplied key.
// FUNCTION: 0x00960450
GRefCountBaseImpl* FUN_00960450(int a, unsigned b, GFxFont* source, FUN_0090BE50_Class* library) {
 ResourceHandle handle;
 FUN_0095EBD0(&handle,a,b,source);
 State value = {0, 0}; GRefCountBaseImpl* result=0;
 if (library->FUN_0090BE50(&value,&handle)==3) {
  GFxFont* font=source->vf1(a,b);
  if (font) {
   void* mem=GMemory::Alloc(0x2c);
   if (mem) result=new(mem) GFxFontResource(font,&handle);
   else result=0;
  }
  if (result) value.owner->FUN_0090BC40(result);
  else value.owner->FUN_0090BCE0("");
  if (font) font->unk8->release(font,0);
 } else result=FUN_0090B860(&value.state);
 if (value.state==1) ((GFxResource*)value.owner)->Release();
 else if (value.state>=2) ((GFxResource*)value.owner)->unk8->release((GFxFont*)value.owner,0);
 if (handle.ops) handle.ops->Release(handle.value);
 return result;
}


