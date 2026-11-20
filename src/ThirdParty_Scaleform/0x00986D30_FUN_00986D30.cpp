struct Object;
struct Ops { void (__thiscall *addref)(Object*); void (__fastcall *release)(Object*, int); };
struct Object { int unk0, unk4; Ops* unk8; };
struct Key { Object* p; unsigned FUN_009A0530(Object*); };
struct Table { int unk0; unsigned unk4; };
struct Container { Table* unk0; int FUN_00986D90(Key*, unsigned); int FUN_00986D30(Key*); };
// Looks up a key using its object's hash and the table mask.
// FUNCTION: 0x00986D30
int Container::FUN_00986D30(Key* key) {
    if (!unk0) return -1;
    Key hashFunctor;
    Object* p = key->p;
    if (p) p->unk8->addref(p);
    unsigned hash = hashFunctor.FUN_009A0530(p);
    unsigned index = unk0->unk4 & hash;
    if (p) p->unk8->release(p, 0);
    return FUN_00986D90(key, index);
}


