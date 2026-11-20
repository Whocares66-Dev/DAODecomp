#include <string.h>
// Calls virtual slot 0x30 with a temporary string node built from a C string.
struct StrNode {
    int unk0, unk4, unk8;
    int refCount;
    void FUN_009802B0();
};
struct StrPool {
    StrNode* FUN_00980310(const char* s, int len, int flag);
};
struct StrHolder {
    StrNode* node;
};
struct Sub {
    char pad2[0x22c];
    StrPool pool;
};
struct Owner {
    char pad[0x10];
    Sub sub;
};
struct Ctx {
    Owner* owner;
};
struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Slot30(Ctx* ctx, StrHolder* s, int a, int b);
    bool FUN_009202F0(Ctx* ctx, const char* name, int a, int b);
};

static __forceinline int StrLen(const char* s)
{
    const char* e = s + 1;
    char c;
    do {
        c = *s;
        s++;
    } while (c);
    return (int)(s - e);
}

// FUNCTION: 0x009202F0
bool Obj::FUN_009202F0(Ctx* ctx, const char* name, int a, int b)
{
    StrHolder h;
    Sub* sub = &ctx->owner->sub;
    const char* nm = name;
    h.node = sub->pool.FUN_00980310(nm, (int)strlen(nm), 0);
    h.node->refCount++;
    bool r = Slot30(ctx, &h, a, b);
    StrNode* n = h.node;
    n->refCount--;
    if (n->refCount == 0)
        n->FUN_009802B0();
    return r;
}
