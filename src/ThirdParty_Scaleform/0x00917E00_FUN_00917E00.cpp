struct Unnamed_00917E00 {
    char pad0[0x10];
    int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    int FUN_00917E00(const Unnamed_00917E00& other);
};
// Compares eight fields of two objects.
// FUNCTION: 0x00917E00
int Unnamed_00917E00::FUN_00917E00(const Unnamed_00917E00& other) {
    return unk10 == other.unk10 && unk14 == other.unk14 &&
        unk18 == other.unk18 && unk1C == other.unk1C &&
        unk20 == other.unk20 && unk24 == other.unk24 &&
        unk28 == other.unk28 && unk2C == other.unk2C;
}
