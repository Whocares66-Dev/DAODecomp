class Owner_009898A0 {
public:
    char pad0[12];
    int unkC;
    int FUN_0098A030(int);
};
struct Entries { Owner_009898A0** unk0; int unk4; };
struct Iterator { Entries* entries; int index; };
struct FUN_00987A30_Object {
    char pad0[0x20];
    int unk20;
    int unk24;
    int* Get(int*, int, int*);
    bool FUN_0098A530(int*, int*, int);
};
// Looks up an entry and returns its values, falling back to defaults.
// FUNCTION: 0x0098A530
bool FUN_00987A30_Object::FUN_0098A530(int* out1, int* out2, int key) {
    Iterator it;
    Get((int*)&it, key, &key);
    int value2 = 0;
    int value1 = 0;
    bool found = false;
    if (it.entries && it.index >= 0 && it.index < it.entries->unk4) {
        Owner_009898A0* entry = it.entries->unk0[it.index];
        value1 = entry->FUN_0098A030(key);
        value2 = entry->unkC;
        found = true;
    }
    if (!value1) value1 = unk24;
    if (!value2) value2 = unk20;
    if (out1) *out1 = value1;
    if (out2) *out2 = value2;
    return found;
}
