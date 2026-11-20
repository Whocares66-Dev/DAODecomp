struct GASValue {
    unsigned char type;
    unsigned char b;
    int pad4;
    double d;
    GASValue() : type(0), b(0) {}
    void FUN_00983360();
};

struct GASMemberPair {
    void* name;
    GASValue* value;
};

struct GASObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool FindMember(void* a, void* b, GASValue* out);
    char pad[4];
    struct Table { void FUN_0099C9C0(GASMemberPair* p); } tbl;
    bool Set(void* a, void* b, unsigned char flag);
};

// Looks up a member through virtual slot 7, then stores it in the table at +8.
// FUNCTION: 0x0099D290
bool GASObject::Set(void* a, void* b, unsigned char flag)
{
    GASValue v;
    if (FindMember(a, b, &v)) {
        v.b = flag;
        GASMemberPair p;
        p.name = b;
        p.value = &v;
        tbl.FUN_0099C9C0(&p);
        if (v.type >= 5) v.FUN_00983360();
        return true;
    }
    if (v.type >= 5) v.FUN_00983360();
    return false;
}
