#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct RefObj { char pad[12]; volatile int refs; void FUN_009802B0(); };
struct Value { unsigned char type; char pad[3]; RefObj* object; void FUN_00983360(); };
struct Text { unsigned flags; int unk4, unk8; char data[1]; int extra; };
struct Wrapper { Text** FUN_00990E20(void*); };
struct Container { RefObj* FUN_009803E0(char*, unsigned); };
struct Context { char pad[0x78]; Container* container; void FUN_0093DA90(void*, Value*, int, char); };
struct Movie { virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4(); virtual void* v5(); virtual void* v6(); virtual void* v7(); virtual void* v8(); virtual void* v9(); virtual void* v10(); virtual void* v11(); virtual void* v12(); virtual void* v13(); virtual void* v14(); virtual void* v15(); virtual void* v16(); virtual void* v17(); virtual void* v18(); virtual void* v19(); virtual void* v20(); virtual void* v21(); virtual void* v22(); virtual Context* v23(); char pad[0x98]; Wrapper* wrapper; char padA0[0x10]; Text* text; Value value; void FUN_00920A60(); };
// Updates the stored value and forwards it to the context.
// FUNCTION: 0x00920A60
void Movie::FUN_00920A60() {
 Text** volatile p = &text;
 if (*(int*)((char*)text + 0x14)) {
  Context* ctx = v23();
  if (ctx) {
   Text* temp;
   Wrapper* w = wrapper;
   Text* t = *w->FUN_00990E20(&temp);
   unsigned n = t->flags; Container* c = ctx->container; char* data = t->data; RefObj* obj = ((Container*)((char*)c + 0x23c))->FUN_009803E0(data, n & 0x7fffffff);
   ++obj->refs;
   Value* v = &value;
   if (v->type >= 5) v->FUN_00983360();
   v->type = 5; v->object = obj; ++obj->refs;
   if (--obj->refs == 0) obj->FUN_009802B0();
   Text* release = temp;
   if (InterlockedExchangeAdd((LONG*)&release->unk8, -1) - 1 == 0) GMemory::Free(release);
   ctx->FUN_0093DA90(p, v, 0, 1);
  }
 }
}



