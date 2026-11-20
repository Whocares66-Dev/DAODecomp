struct Obj;
struct ObjVt {
    void (__thiscall *AddRef)(Obj* self);
    void (__fastcall *Release)(Obj* self, int flags);
};
struct Obj {
    int unk0;
    int unk4;
    ObjVt* vt;
};
struct Ptr {
    Obj* p;
};
struct Table {
    int unk0;
    unsigned mask;
};
struct Hasher {
    unsigned Hash(Obj* o);
};
struct HashSet {
    Table* table;
    int FUN_00985640(const Ptr* key, unsigned hash);
    int Find(const Ptr* key);
};

// FUNCTION: 0x00986110
int HashSet::Find(const Ptr* key)
{
    if (!table)
        return -1;
    Hasher hf;
    Obj* o = key->p;
    if (o)
        o->vt->AddRef(o);
    unsigned hv = hf.Hash(o);
    unsigned h = table->mask & hv;
    if (o)
        o->vt->Release(o, 0);
    return FUN_00985640(key, h);
}
