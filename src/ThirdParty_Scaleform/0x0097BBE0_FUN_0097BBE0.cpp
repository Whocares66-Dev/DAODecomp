struct GFxASCharacter;
struct Object;
struct ObjectVtable {
    void (__thiscall *lock)(Object*);
    void (__fastcall *unlock)(Object*, int);
};
struct InterfaceVtable {
    void* slots[10];
    void (__thiscall *invoke)(void*, int, int, int);
};
struct Object {
    int pad[2];
    ObjectVtable* table;
    int unkC;
    InterfaceVtable* iface;
};
struct CharacterVtable {
    void* slots[53];
    Object* (__thiscall *get)(GFxASCharacter*);
};
struct GFxASCharacter {
    CharacterVtable* table;
    void FUN_0097BBE0(int, int, int);
};
// Acquires an object, invokes its interface, and releases it.
// FUNCTION: 0x0097BBE0
void GFxASCharacter::FUN_0097BBE0(int a, int b, int c) {
    GFxASCharacter* parent = (GFxASCharacter*)((char*)this - 0x6c);
    Object* p = parent->table->get(parent);
    if (p) {
        p->table->lock(p);
        p->iface->invoke(&p->iface, a, b, c);
        p->table->unlock(p, 0);
    }
}
