#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct Ref { int unk0, unk4; LONG count; };
struct Value { Ref* ref; int a,b,c,d; };
struct Handler { virtual void f0(); virtual void f1(); virtual void f2(Value*); };
struct Data { int pad[7]; Handler* handler; };
struct Object { int pad[6]; Data* data; void FUN_00918270(Ref**, int*); };
// Copies a reference and four values into a temporary and forwards it to the handler.
// FUNCTION: 0x00918270
void Object::FUN_00918270(Ref** ref, int* values) {
    if (data->handler) {
        Handler* h = data->handler;
        int d=values[3], c=values[2], b=values[1], a=values[0];
        Value v; v.ref=*ref; InterlockedExchangeAdd(&v.ref->count, 1);
        v.a=a; v.b=b; v.c=c; v.d=d;
        h->f2(&v);
        Ref* r = v.ref; if (InterlockedExchangeAdd(&r->count, -1) - 1 == 0) GMemory::Free(r);
    }
}



