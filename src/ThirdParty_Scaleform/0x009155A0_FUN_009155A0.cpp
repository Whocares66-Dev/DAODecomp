struct Vt {
    void (__fastcall *addref)(void* self);
    void (__fastcall *release)(void* self, int flag);
};

struct Obj {
    int unk0;
    int unk4;
    Vt* vt;
    int unkC;
    unsigned hash;
};

__forceinline unsigned GetHash(Obj** p) { return (*p)->hash; }

struct Hdr {
    int unk0;
    unsigned mask;
    int unk8;
    int unkC;
};

struct Table {
    Hdr* data;
    int Find(Obj** p, int key);
    void FUN_00914F10(Obj** p, unsigned h);
    void FUN_009155A0(Obj** p);
};

// Replaces the entry for *p in the hash table, or adds a new one.
// FUNCTION: 0x009155A0
void Table::FUN_009155A0(Obj** p) {
    Obj* o = *p;
    unsigned h = GetHash(p);
    Hdr* d = data;
    if (d) {
        int i = Find(p, d->mask & h);
        if (i >= 0) {
            Obj** slot = (Obj**)((char*)d + 0x10 + i * 12);
            Obj* q = o;
            if (q) q->vt->addref(q);
            if (*slot) (*slot)->vt->release(*slot, 0);
            *slot = *p;
            return;
        }
    }
    FUN_00914F10(p, h);
}


