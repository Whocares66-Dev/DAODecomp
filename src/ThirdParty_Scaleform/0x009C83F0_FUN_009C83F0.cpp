#include "GRefCountBase.h"
// The verified renderer header does not expose the legacy Cxform type.
namespace Rendering {
#include "GRenderer.h"
}
struct Log;
struct Value; struct State { char pad[8]; char* unk08; char pad0c[12]; Log* unk18; int unk1c; Value* FUN_00983430(unsigned); bool FUN_00982E20(int); };
struct Value { int FUN_00983120(Log*); };
namespace GRenderer { struct Cxform { float v[8]; Cxform(); }; }
struct Unknown { void Update(float*); };
struct VTableObject { virtual void a(); virtual void b(); virtual int c(); };
struct Object { char pad[0x10]; VTableObject obj; char pad14[0x1c]; float values[8]; };
struct Entry { int data[4]; Entry() { *(char*)data = 0; } float FUN_00983A20(Log*); };
extern bool __fastcall FUN_00982E20(void*, void*, int);
struct FUN_00982E40 { void Run(const char*, int, int); };
extern Value* __fastcall FUN_00983430(State*, void*, unsigned);
extern void __stdcall FUN_00416DA0(Entry*, int, int, void (*)(Entry*));
extern void FUN_0091F990(Entry*);
extern void FUN_009C8350(Log*, Object*, Entry*);
// Applies a color transform to the object associated with the argument.
// FUNCTION: 0x009C83F0
void FUN_009C83F0(State* state) {
 if (state->unk1c > 0) {
  Object* obj = (Object*)state->FUN_00983430(0)->FUN_00983120(state->unk18);
  if (obj) {
   if (!state->FUN_00982E20(0x12)) { ((FUN_00982E40*)state)->Run("ColorTransform", 0, 0); return; }
   Unknown* dest = state->unk08 ? (Unknown*)(state->unk08 - 0x10) : 0;
   if (obj->obj.c() == 0x12) { ((Unknown*)((char*)dest + 0x30))->Update(obj->values); return; }
   Entry entries[8];
   FUN_009C8350(state->unk18, obj, entries);
   GRenderer::Cxform cx;
   cx.v[0] = entries[0].FUN_00983A20(state->unk18);
   cx.v[2] = entries[1].FUN_00983A20(state->unk18);
   cx.v[4] = entries[2].FUN_00983A20(state->unk18);
   cx.v[6] = entries[3].FUN_00983A20(state->unk18);
   cx.v[1] = entries[4].FUN_00983A20(state->unk18);
   cx.v[3] = entries[5].FUN_00983A20(state->unk18);
   cx.v[5] = entries[6].FUN_00983A20(state->unk18);
   cx.v[7] = entries[7].FUN_00983A20(state->unk18);
   ((Unknown*)((char*)dest + 0x30))->Update(cx.v);
   FUN_00416DA0(entries, 16, 8, FUN_0091F990);
  }
 }
}




