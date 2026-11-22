#include "Command.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct RefObj { char pad[12]; unsigned refs; __forceinline void AddRef() { refs++; } __forceinline void Release() { refs--; if (refs == 0) FUN_009802B0(); } void FUN_009802B0() throw(); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*) throw(); };
struct Context;
struct RefPtr { RefObj* p; __forceinline const RefPtr& Set(Context* context, const char* name); RefPtr() throw() : p(0) {} RefPtr(RefObj* q) throw() : p(q) { p->AddRef(); } RefPtr(const RefPtr& q) throw() : p(q.p) { p->AddRef(); } operator RefObj*() const { return p; } ~RefPtr() throw() { p->Release(); } };
struct Movie { char pad[16]; RefPtr resource; char pad14[0x228]; FUN_009804B0Receiver lookup; };
struct Context { char pad[0x78]; Movie* movie; };
__forceinline const RefPtr& RefPtr::Set(Context* context, const char* name) { Movie* movie = context->movie; p = movie->lookup.FUN_009804B0(name); p->AddRef(); _ReadWriteBarrier(); return *this; }
struct GFxSprite { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual Context* v23() throw(); void FUN_00965050(int*) throw(); void FUN_00967740(int*, RefObj**) throw(); void AddDisplayObject(int*, RefObj**, void*, int, bool, int, int, int, int) throw(); };
// Scaleform display-list command; distinct from the gameplay Command in Command.h.
struct ScaleformDisplayListCommand { int unk0; int unk4; const char* unk8; char padC[0x50]; int unk5C; int unk60; void FUN_0094D950(int*, GFxSprite*, int); };
// Executes a display-list command using its referenced resource.
// FUNCTION: 0x0094D950
void ScaleformDisplayListCommand::FUN_0094D950(int* arg, GFxSprite* sprite, int value) {
 switch (unk5C) {
 case 0: { Context* context = sprite->v23(); RefPtr local = !unk8 ? context->movie->resource : RefPtr().Set(context, unk8); sprite->AddDisplayObject(arg, &local.p, &unk60, 0, unk4 != 4, value, 1, 0, 0);  break; }
 case 1: sprite->FUN_00965050(arg); return;
 case 2: { Context* context = sprite->v23(); RefPtr local = !unk8 ? context->movie->resource : RefPtr().Set(context, unk8); sprite->FUN_00967740(arg, &local.p);  break; }
 }
}




