__forceinline void* operator new(unsigned, void* p) { return p; }
struct Ctx;
struct GASValue {
    unsigned char type; unsigned char pad1, pad2, pad3; int data[3];
    GASValue(int*) throw(); GASValue() {}
    void FUN_00983360() throw();

};
struct Obj { bool FUN_009202F0(Ctx*, const char*, const GASValue&, const bool&) throw(); };
struct Entry { const char* name; int* value; };
extern Entry DAT_00B4FF54[];
// Registers named function values from the table on the supplied object.
// FUNCTION: 0x009A4170
bool FUN_009A4170(Ctx* ctx, Obj* obj) {
    Obj* target = obj;
    if (!target) return false;
    for (int i = 0; DAT_00B4FF54[i].name; ++i) {

        GASValue value;
        target->FUN_009202F0(ctx, DAT_00B4FF54[i].name, *new (&value) GASValue(DAT_00B4FF54[i].value), true);
        if (value.type >= 5) value.FUN_00983360();
    }
    return true;
}




