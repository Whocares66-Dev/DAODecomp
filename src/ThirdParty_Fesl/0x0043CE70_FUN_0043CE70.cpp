#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
extern int DAT_00AE5758, DAT_00AE56F8;
namespace Fesl { struct FeslDate { void FeslDate_Constructor_or_Destructor(void*, void*); }; }
void __stdcall FUN_0041CEC0(void*, int);
struct Elem88 { char data[0x88]; };
struct Elem20 { char data[0x20]; };
template<class T> struct Vec { T* first; T* last; T* end; int alloc; void FUN_00438ED0(T*, T*); };
struct FeslTail10 { int vtable; Vec<Elem20> a; char pad[0x2c]; Vec<Elem88> b; void FUN_0043CE70(); };
__forceinline void clear88(Vec<Elem88>* v) {
 ((Fesl::FeslDate*)v)->FeslDate_Constructor_or_Destructor(v->first,v->last);
 if (v->first) ((void (__thiscall *)(int*, void*, int))FUN_0041CEC0)(&v->alloc,v->first,(v->end-v->first)*0x88);
}
__forceinline void clear20(Vec<Elem20>* v) {
 v->FUN_00438ED0(v->first,v->last);
 if (v->first) ((void (__thiscall *)(int*, void*, int))FUN_0041CEC0)(&v->alloc,v->first,(v->end-v->first)*0x20);
}
// Releases the two embedded collections and resets their vtables.
// FUNCTION: 0x0043CE70
void FeslTail10::FUN_0043CE70() {
 Vec<Elem88>* x = &b; _ReadWriteBarrier();
 vtable = (int)&DAT_00AE5758; _ReadWriteBarrier();
 clear88(x);
 Vec<Elem20>* y = &a; _ReadWriteBarrier();
 vtable = (int)&DAT_00AE56F8; _ReadWriteBarrier();
 clear20(y);
}

