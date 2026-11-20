struct GArrayDataBase { int a, b, c; void Clear(); };
struct Res {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void Release(void* slot, int mode);
};
struct Ref { Res* p; int x; };
__forceinline void Rel(Ref& r, int m) { if (r.p) r.p->Release(&r, m); r.p = 0; r.x = 0; }
struct Inner {
    char pad0[0x14];
    GArrayDataBase arr;
    Ref ref;
};
namespace GMemory { void __stdcall Free(void* ptr); }
void __fastcall FUN_009E33D0(void* param_1);

struct Holder {
    char pad0[4];
    GArrayDataBase arr4;
    Ref ref10;
    GArrayDataBase arr18;
    Inner* inner;
    char pad28[0x3c - 0x28];
    char sub3c[0x10];
    Ref ref4c;
    void Destroy();
};

// FUNCTION: 0x009D37A0
void Holder::Destroy()
{
    Rel(ref4c, 1);
    Rel(ref10, 1);
    Inner* i = inner;
    if (i) {
        Rel(i->ref, 2);
        i->arr.Clear();
        GMemory::Free(i);
    }
    FUN_009E33D0(sub3c);
    arr18.Clear();
    arr4.Clear();
}
