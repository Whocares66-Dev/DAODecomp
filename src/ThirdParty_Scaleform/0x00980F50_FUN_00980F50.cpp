struct GMemory { static void __stdcall Free(void* ptr); };

struct Q;
struct QTable { int (__thiscall *fn)(Q* self); };
struct Q { int unk0; int unk4; QTable* table; };
static __forceinline void AddRef(Q* p)
{
    if (p)
        p->table->fn(p);
}
struct RefBlock { int refCount; char flag; };

struct RefHolder {
    RefBlock* block;
    Q* obj;
    Q** FUN_00980F50(Q** out);
};

// Drops the unshared block when set, then calls the object's first table function and returns the object.
// FUNCTION: 0x00980F50
Q** RefHolder::FUN_00980F50(Q** out)
{
    if (obj != 0 && block->flag == 0) {
        RefBlock* b = block;
        if (b != 0 && --b->refCount == 0)
            GMemory::Free(b);
        block = 0;
        obj = 0;
    }
    Q* q = obj;
    AddRef(q);
    *out = q;
    return out;
}
