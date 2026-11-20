namespace GMemory { void __stdcall Free(void* ptr); }
struct Target;
struct Ops {
    void (__fastcall *f0)(Target* self);
    void (__fastcall *f1)(Target* self, int arg);
};
struct Target {
    char pad0[8];
    Ops* ops;
    char pad1[0x4c];
    unsigned char FUN_009B3C90(unsigned offset);
};
struct Counted { int refs; char flag; };
struct Holder {
    char pad0[0x54];
    Counted* counted;
    Target* target;
    unsigned char Run(unsigned offset);
};

// Runs a query on the target with its ops bracketed; 0 if no target.
// FUNCTION: 0x00934280
unsigned char Holder::Run(unsigned offset) {
    if (target && !counted->flag) {
        Counted* c = counted;
        if (c) {
            if (--c->refs == 0)
                GMemory::Free(c);
        }
        counted = 0;
        target = 0;
    }
    Target* t = target;
    if (t) {
        t->ops->f0(t);
        t->ops->f0(t);
        t->ops->f1(t, 0);
        unsigned char r = t->FUN_009B3C90(offset);
        t->ops->f1(t, 0);
        return r;
    }
    return 0;
}
