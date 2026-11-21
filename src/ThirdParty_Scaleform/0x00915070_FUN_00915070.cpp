#include <windows.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Data { unsigned length, capacity; volatile LONG refs; };
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
int** __fastcall FUN_0090F280(int**);
struct GFxLoadStates;
struct LoadVTable { void* unk0; void (__fastcall *release)(GFxLoadStates*, int); };
struct GRefCountBaseImpl { int unk0; unsigned unk4; LoadVTable* unk8; GRefCountBaseImpl() : unk4(0x56471e89), unk8((LoadVTable*)0x9fe1234a) {} };
struct GFxLoadStates : GRefCountBaseImpl { char padC[0x2c]; int unk38; char pad3C[8]; char unk44; char pad45[15]; GFxLoadStates(void*, int*, int); };
inline void* operator new(unsigned, void* p) { return p; }
int __cdecl FUN_009145A0(GFxLoadStates*, void*, unsigned, int);
__forceinline void releaseData(Data* p) { if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p); }
// Creates load states and loads from a reference-counted string.
// FUNCTION: 0x00915070
int __fastcall FUN_00915070(void* self, void*, const char* name, unsigned flags) {
 GFxLoadStates* p = (GFxLoadStates*)GMemory::Alloc(0x54);
 if (p) { p->unk4 = 0x56471e89; p->unk8 = (LoadVTable*)0x9fe1234a; p = new (p) GFxLoadStates(self, 0, 0); } else p = 0;
 if (flags & 0x40) p->unk44 = 1;
 if (!p->unk38) { p->unk8->release(p, 0); return 0; }
 struct { int zero; Object s; int* q; } local;
 local.zero = 0;
 local.s.FUN_0090F2A0(name);
 FUN_0090F280(&local.q);
 int result = FUN_009145A0(p, &local.zero, flags, 0);
 releaseData((Data*)local.q);
 releaseData(local.s.data);
 p->unk8->release(p, 0);
 return result;
}



