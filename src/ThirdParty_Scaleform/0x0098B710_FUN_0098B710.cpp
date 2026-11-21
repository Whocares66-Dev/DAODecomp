struct Ref;
struct Ops { void (__thiscall *add)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int unk0, unk4; Ops* unk8; };
struct Key { Ref* p; unsigned FUN_009A0770(Ref*); };
struct Entry { Ref* p; int unk4, unk8; };
struct Table { int unk0; unsigned mask; int unk8, unkC; Entry entries[1]; };
struct Hash { Table* table; int FUN_00985640(Key*, unsigned); void FUN_0098B390(Key*, unsigned); void FUN_0098B710(Key*); };
// Replaces a matching key or inserts it into the hash table.
// FUNCTION: 0x0098B710
void Hash::FUN_0098B710(Key* key) {
    Key* k = key;
    Ref* p = k->p;
    if (p) p->unk8->add(p);
    unsigned hash = ((Key*)&key)->FUN_009A0770(p);
    key = (Key*)hash;
    if (p) p->unk8->release(p, 0);
    int index;
    if (table) {
    index = FUN_00985640(k, table->mask & hash);
    if (index >= 0) {
        p = k->p;
        if (p) p->unk8->add(p);
        Entry* entry = &table->entries[index];
        if (p) p->unk8->add(p);
        if (entry->p) entry->p->unk8->release(entry->p, 0);
        entry->p = p;
        if (p) p->unk8->release(p, 0);
        return;
    }
    hash = (unsigned)key;
    }
    FUN_0098B390(k, hash);
}








