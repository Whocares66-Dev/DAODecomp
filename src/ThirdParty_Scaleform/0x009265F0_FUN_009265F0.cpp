#include <string.h>

struct RefObj;
struct RefOps { void (__thiscall *fn)(RefObj*); };
struct RefObj { int unk0; int unk4; RefOps* ops; };

struct Pair { int a; int b; };

struct Elem20 {
    Pair ab;
    RefObj* ref;
    int d;
    int e;
};

struct Elem20Array {
    Elem20* data;
    unsigned size;
    void FUN_00925040(unsigned n);
    // Inserts an element at index, shifting later ones up and addref'ing its ref.
    void InsertAt(unsigned index, const Elem20& v);
};

// FUNCTION: 0x009265F0
void Elem20Array::InsertAt(unsigned index, const Elem20& v)
{
    FUN_00925040(size + 1);
    if (index < size - 1)
        memmove(&data[index + 1], &data[index], (size - index - 1) * sizeof(Elem20));
    Elem20* p = &data[index];
    if (p) {
        int b = v.ab.b;
        p->ab.a = v.ab.a;
        p->ab.b = b;
        RefObj* r = v.ref;
        if (r) {
            RefOps* o = r->ops;
            void (__thiscall *f)(RefObj*) = o->fn;
            f(r);
        }
        p->ref = v.ref;
        p->d = v.d;
        p->e = v.e;
    }
}
