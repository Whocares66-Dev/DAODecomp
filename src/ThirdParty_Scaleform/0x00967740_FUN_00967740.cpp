// Sprite::ReplaceDisplayObject-style handler: looks up the character by cid, instantiates and replaces.
struct Holder;
struct CharDef;
struct CharId { unsigned id; CharId(const CharId& o) : id(o.id) {} };
struct Inst {
    struct Vt { int pad[1]; void (__fastcall *release)(Inst*, int); };
    int unk0;
    int unk4;
    Vt* vt8;
};
struct Out { CharDef* def; int extra; };
struct CharDef {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual Inst* Create(void* parent, CharId cid, int extra);
};
struct CidMap {
    void Get(Out* out, CharId cid);
};
struct Cmd { char pad[0x44]; CharId cid; };
void FUN_00966E50(Holder* h, const char* fmt, ...);
struct Sprite {
    char pad[0x10];
    char log[0x64];
    CidMap* map;
    void FUN_00965070(Cmd* c, Inst* i, int x);
    void FUN_00967740(Cmd* c, int arg2);
};
// FUNCTION: 0x00967740
void Sprite::FUN_00967740(Cmd* c, int arg2)
{
    Out o;
    map->Get(&o, c->cid);
    if (!o.def) {
        FUN_00966E50((Holder*)((char*)this + 0x10), "Sprite::ReplaceDisplayObject(): unknown cid = %d\n", (unsigned short)c->cid.id);
        return;
    }
    Inst* i = o.def->Create(this, c->cid, o.extra);
    FUN_00965070(c, i, arg2);
    if (i)
        i->vt8->release(i, 0);
}
