namespace OC3Ent { namespace Face { struct FxName { static int* NullName; }; } }
struct Entry { int unk0; int* name; int pad[6]; };
struct Outer {
    char pad[0x38]; Entry* entries; int unk3C; unsigned count;
    __declspec(noinline) int FUN_00A13FA0(int** p);
    void FUN_00A14270(int);
    void FUN_00A14770(int);
};
__declspec(noinline) int Outer::FUN_00A13FA0(int** p) {
    for (unsigned i = 0; i < count; ++i) {
        if (!entries[i].name) entries[i].name = OC3Ent::Face::FxName::NullName;
        if (*entries[i].name == **p) return i;
    }
    return -1;
}
// Adds the value when its key is absent.
// FUNCTION: 0x00A14770
void Outer::FUN_00A14770(int value) {
    if (FUN_00A13FA0(reinterpret_cast<int**>(value + 4)) == -1)
        reinterpret_cast<Outer*>(reinterpret_cast<char*>(this) + 0x38)->FUN_00A14270(value);
}
