#include <windows.h>
struct Buffer { unsigned size; int unk4; long refs; int data[1]; };
int** __fastcall FUN_0090F280(int**);
struct Array { Buffer* p; void FUN_0090F450(unsigned); };
struct RefObj { char pad[12]; volatile int refs; void FUN_009802B0(); };
struct Value { unsigned char type; char pad[3]; RefObj* object; void FUN_00983360(); };
struct Span { int* data; unsigned count; };
struct Pool { RefObj* FUN_009803E0(Span); };
struct Context { char pad[0x78]; struct Inner* inner; };
struct Inner { char pad[0x23c]; Pool pool; };
struct State { char* FUN_00983430(unsigned); char pad[4]; Value* value; char pad8[0x10]; Context* context; int count; };
char* __fastcall FUN_00983430(State*, void*, unsigned);
struct Number { double FUN_00983A20(Context*); };
struct GMemory { static void __stdcall Free(void*); };
__forceinline RefObj* Build(Inner* inner, Buffer* buffer, unsigned count) { Span span; span.count = count & 0x7fffffff; span.data = buffer->data; return inner->pool.FUN_009803E0(span); }
// Converts the arguments to integers and stores the resulting object.
// FUNCTION: 0x009B5450
void FUN_009B5450(State* state) {
 Array a;
 FUN_0090F280((int**)&a);
 for (int i=0; i<state->count; ++i) {
  unsigned n = (unsigned)((Number*)state->FUN_00983430(i))->FUN_00983A20(state->context); a.FUN_0090F450(n);
 }
 Inner* inner = state->context->inner; Buffer* buffer = a.p; unsigned count = buffer->size; RefObj* obj = Build(inner, buffer, count);
 ++obj->refs;
 Value* v = state->value;
 if (v->type >= 5) v->FUN_00983360();
 v->type = 5;
 v->object = obj;
 ++obj->refs;
 if (--obj->refs == 0) obj->FUN_009802B0();
 Buffer* p = a.p;
 if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
}


