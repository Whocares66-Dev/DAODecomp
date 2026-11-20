struct GMemory { static void __stdcall Free(void* ptr); };

struct RefObj {
    int a, b, c; int refCount;
    void FUN_009802B0();
    __forceinline void Release() { if (--refCount == 0) FUN_009802B0(); }
};
struct Val { unsigned char type; char pad[15]; void FUN_00983360(); };
struct Entry { int key; RefObj* obj; Val v; };
struct Table { int pad; int mask; Entry e[1]; };
struct Holder { Table* t; void FUN_00924F90(); };

// Releases every live entry of the table and frees it.
// FUNCTION: 0x00924F90
void Holder::FUN_00924F90()
{
    if (t) {
        unsigned i, n;
        for (i = 0, n = t->mask; i <= n; i++) {
            Entry* e = &t->e[i];
            if (e->key != -2) {
                if (e->v.type >= 5)
                    e->v.FUN_00983360();
                e->obj->Release();
                e->key = -2;
            }
        }
        GMemory::Free(t);
        t = 0;
    }
}
