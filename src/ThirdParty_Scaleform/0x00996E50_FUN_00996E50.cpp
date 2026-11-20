class FUN_Holder {
public:
    unsigned int unk0;

    char pad4[7];
    unsigned char unkB;
    char padC[0x14];
    unsigned int unk20;
    bool Check();
    __forceinline unsigned Value() const { unsigned char flag = (unsigned char)(unk0 >> 31); if (flag & 1) return unkB; return unk20; }
};
struct EntryArray { FUN_Holder** entries; unsigned int count; };
class ScaleformObject {
public:
    char pad0[0x2c];
    EntryArray unk2C;
    bool ProcessFlags();
    unsigned int FUN_00996E50(int index, bool* out);
};
// Retrieves an entry value and optionally its checked flag.
// FUNCTION: 0x00996E50
unsigned int ScaleformObject::FUN_00996E50(int index, bool* out) {
    ProcessFlags();
    EntryArray* arr = &unk2C;
    if (!arr || (unsigned int)index >= arr->count || index < 0) {
        if (out) *out = false;
        return -1;
    }
    if (out != 0) { bool value = arr->entries[index]->Check(); *out = value; }
    return arr->entries[index]->Value();
}



