namespace Fesl {
struct FeslDate { int unk4, unk8, unkC; FeslDate(); };
struct Allocator {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void Free(void* p, int n);
    static Allocator* GetInstance();
};
}
inline void* operator new(unsigned int, void* p) { return p; }
struct Thing { int pad0[0x148 / 4]; Fesl::FeslDate date; int pad154[(0x340 - 0x154) / 4]; Thing(); };

struct Sub { void FUN_004314F0(const Thing& t); void FUN_00433800(); void FUN_00433890(); };
struct Holder {
    Sub* a; Sub* b; Sub* c; Sub* d;
    char pad[0x92c - 0x10];
    void* buf;
    void FUN_00433A90();
};
struct Obj1 { void FUN_00433800(); };
struct Obj2 { void FUN_00433890(); };

// FUNCTION: 0x00433A90
void Holder::FUN_00433A90()
{
    d->FUN_004314F0(Thing());
    ((Obj1*)((char*)a + 4))->FUN_00433800();
    ((Obj2*)((char*)b + 4))->FUN_00433890();
    ((Obj2*)((char*)c + 4))->FUN_00433890();
    if (buf != 0) {
        Fesl::Allocator::GetInstance()->Free(buf, 0);
        buf = 0;
    }
    ((char*)this)[0x46c] = 0;
    ((char*)this)[0x86c] = 0;
}
