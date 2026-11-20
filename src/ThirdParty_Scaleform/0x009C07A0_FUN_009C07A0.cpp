// Forwards a 4-argument call to FUN_009C0300 on the object at this-0x34, wrapping the 4th argument's refcounted object.
struct RC { int pad[3]; int refCount; };
struct Holder { RC* rc; };
struct Arg4 { RC* FUN_0097DC20(); };
void FUN_009802B0_(RC*);
struct Target {
    void FUN_009C0300(int a, int b, int c, void* d, int e, int f);
};
struct Obj {
    void FUN_009802B0();
};
struct Rc2 { int pad[3]; int refCount; void FUN_009802B0(); };
struct Arg { struct Inner { char pad[0xc]; Rc2* p; }; Inner* FUN_0097DC20(); };

struct Self {
    void FUN_009C07A0(int a, int b, int d, Arg* c);
};

// FUNCTION: 0x009C07A0
void Self::FUN_009C07A0(int a, int b, int d, Arg* c)
{
    if (c) {
        Rc2* r = c->FUN_0097DC20()->p;
        r->refCount++;
        Rc2* local = r;
        ((Target*)((char*)this - 0x34))->FUN_009C0300(a, b, 0x60, &local, 0, d);
        if (--r->refCount == 0)
            r->FUN_009802B0();
        return;
    }
    ((Target*)((char*)this - 0x34))->FUN_009C0300(a, b, 0x60, 0, 0, d);
}
