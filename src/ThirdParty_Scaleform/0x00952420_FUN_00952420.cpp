#include <windows.h>
struct Ref { int unk0, unk4; LONG refs; int unkC; };
struct Data { char pad[16]; Data* unk10; void FUN_0091DDC0(int**, int*); };
struct Callback { virtual void v0(); virtual void v1(int*, Data*); };
class GMemory { public: static void __stdcall Free(void*); };
int** __fastcall FUN_0090F280(int**);
class GFxLoadXMLTask { public: char pad[0x18]; Data* unk18; Ref* unk1C; Ref* unk20; Callback* unk24; LONG unk28; void FUN_00952420(); };
// Processes the XML load and signals completion.
// FUNCTION: 0x00952420
void GFxLoadXMLTask::FUN_00952420() {
 struct { int* result; int b; Ref* refs[2]; } locals;
 Ref* a = locals.refs[0] = unk20;
 locals.b = 5;
 InterlockedExchangeAdd(&a->refs, 1);
 Ref* c = locals.refs[1] = unk1C;
 InterlockedExchangeAdd(&c->refs, 1);

 FUN_0090F280(&locals.result);
 unk18->FUN_0091DDC0(&locals.result, &locals.b);
 unk24->v1(locals.result + 3, unk18->unk10->unk10);
 InterlockedExchange(&unk28, 1);
 Ref* r = (Ref*)locals.result;
 if (InterlockedExchangeAdd(&r->refs, -1) - 1 == 0) GMemory::Free(r);
 r = locals.refs[1];
 if (InterlockedExchangeAdd(&r->refs, -1) - 1 == 0) GMemory::Free(r);
 r = locals.refs[0];
 if (InterlockedExchangeAdd(&r->refs, -1) - 1 == 0) GMemory::Free(r);
}





