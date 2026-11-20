#include <windows.h>
struct Ref { int unk0, unk4; volatile LONG refs; };
struct Data { char pad[0x10]; Data* unk10; };
namespace GMemory { void __stdcall Free(void*); }
int** __fastcall FUN_0090F280(int**);
void __fastcall FUN_0091DDC0(Data*, void*, int, int);
struct GFxLoadCSSTask { char pad[0x18]; Data* unk18; Ref* unk1C; Ref* unk20; void** unk24; volatile LONG unk28; void FUN_009524F0(); };
// Loads CSS data, notifies the receiver, and releases temporary references.
// FUNCTION: 0x009524F0
void GFxLoadCSSTask::FUN_009524F0() {
 struct { int* d; int b; Ref* a; Ref* c; } v;
 v.a = unk20;
 v.b = 6;
 InterlockedExchangeAdd(&v.a->refs,1);
 v.c = unk1C;
 InterlockedExchangeAdd(&v.c->refs,1);
 
 FUN_0090F280(&v.d);
 ((void (__thiscall *)(Data*, int, int))FUN_0091DDC0)(unk18, (int)&v.d, (int)&v.b);
 typedef void (__thiscall *Callback)(void**, void*, Data*);
 ((Callback)(*(void***)unk24)[1])(unk24, (char*)v.d+12, unk18->unk10->unk10);
 InterlockedExchange(&unk28,1);
 Ref* p = (Ref*)v.d;
 if (InterlockedExchangeAdd(&p->refs,-1)-1 == 0) GMemory::Free(p);
 p = v.c;
 if (InterlockedExchangeAdd(&p->refs,-1)-1 == 0) GMemory::Free(p);
 p = v.a;
 if (InterlockedExchangeAdd(&p->refs,-1)-1 == 0) GMemory::Free(p);
}




