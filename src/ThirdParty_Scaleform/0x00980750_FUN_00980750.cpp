#include <windows.h>
namespace GMemory { void __stdcall Free(void* ptr); }
struct Data { unsigned length; unsigned capacity; volatile long refs; char text[1]; };
struct Str { Data* data; Str* FUN_0090F2A0(const char*); };
struct Obj {
    void* FUN_0090FC70(void* param_1);
};
struct Entry { int a, b, c; volatile int refs; };
struct Table { Entry* FUN_009803E0(const char* text, unsigned len); };
struct Inner { const char* name; Table* table; };
struct Holder { Inner* inner; Data** FUN_00980750(Data** volatile out); };

static __forceinline void Release(Data* d)
{
    if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0)
        GMemory::Free(d);
}

// Builds an uppercased copy of the name and interns it in the table, returning the entry.
// FUNCTION: 0x00980750
Data** Holder::FUN_00980750(Data** volatile out)
{
    Str tmp;
    Data* up;
    ((Obj*)tmp.FUN_0090F2A0(inner->name))->FUN_0090FC70(&up);
    Release(tmp.data);
    Table* t = inner->table;
    unsigned len = up->length & 0x7fffffff;
    const char* text = up->text;
    Entry* e = t->FUN_009803E0(text, len);
    Data** dest = out;
    e->refs++;
    *dest = (Data*)e;
    Release(up);
    return dest;
}
