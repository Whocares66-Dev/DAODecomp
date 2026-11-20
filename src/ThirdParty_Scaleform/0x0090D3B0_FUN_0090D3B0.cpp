#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct GFxUnknown {
 virtual ~GFxUnknown();
 virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
 virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
 virtual void add(void*); virtual void remove(void*);
 LONG refs;
 __forceinline void AddRef() { InterlockedExchangeAdd(&refs, 1); }
 __forceinline void Release() { if (InterlockedExchangeAdd(&refs, -1) - 1 == 0) delete this; }
};
struct GFxAux { int pad[2]; void** vtable; };
struct GFxObject { int pad[4]; int unk10; GFxUnknown* unk14; GFxAux* unk18; void FUN_0090D3B0(GFxUnknown*); };
__forceinline void Assign(GFxUnknown*& dest, GFxUnknown* p) {
 if (p) p->AddRef();
 if (dest) dest->Release();
 dest = p;
}
// Updates the associated object and its reference count.
// FUNCTION: 0x0090D3B0
void GFxObject::FUN_0090D3B0(GFxUnknown* p) {
 if (unk14 != p) {
  if (unk18) ((void (__fastcall *)(GFxAux*, int))unk18->vtable[1])(unk18, 0);
  unk18 = 0; _ReadWriteBarrier();
  if (unk14) unk14->remove(&unk10);
  if (p) p->add(&unk10);
  Assign(unk14, p);
 }
}


