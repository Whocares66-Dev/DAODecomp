struct Obj;
struct Ops {
    void (__fastcall *first)(Obj*);
    void (__fastcall *second)(Obj*, int);
};
struct Obj {
    int unk0, unk4;
    Ops* ops;
    char pad[0x0c];
    Obj* ptr18;
    char pad2[0x0e];
    unsigned short flags;
    __forceinline bool Has() const { unsigned short w = flags; return ((w >> 9) & 1) != 0; }
};
struct Holder {
    char pad[0x24];
    Obj* cur;
    void FUN_0098BFC0(Obj*);
    void Set(Obj* p);
};

struct Ptr {
    Obj* p;
    Ptr(Obj* o) : p(o) {}
    Obj*& ref() { p = 0; return p; }
    ~Ptr() { if (p) p->ops->second(p, 0); }
};

// Sets the held format, releasing the previous one.
// FUNCTION: 0x0098C0E0
void Holder::Set(Obj* p)
{
    Obj* v = *(p->Has() ? &p->ptr18 : &Ptr(p).ref());
    if (v) {
        FUN_0098BFC0(p);
        return;
    }
    p->ops->first(p);
    if (cur)
        cur->ops->second(cur, 0);
    cur = p;
}
