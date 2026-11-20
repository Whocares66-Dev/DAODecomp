struct FeslPart {
    void* unk0; void* unk4; int unk8;
    char unkC;
    __forceinline void copy(const FeslPart& other, int& dest, const int& value) {
        if (other.unk0) {
            dest = value;
            unk0 = (void* volatile&)other.unk0;
            unk4 = other.unk4;
            unk8 = other.unk8;
        } else {
            dest = value;
            unk4 = 0;
            unk0 = 0;
            unk8 = 1;
        }
        unk8 = other.unk8;
        unkC = 0;
    }
};
struct FeslObject {
    int unk0, unk4;
    short unk8, unkA;
    int unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
    char unk2C; char pad2D[3];
    FeslPart part;
    FeslObject& FUN_0041F8D0(const FeslObject& other);
};
// Copies the object's fields and resets its ownership flag.
// FUNCTION: 0x0041F8D0
FeslObject& FeslObject::FUN_0041F8D0(const FeslObject& other) {
    if (this != &other) {
        unk4 = other.unk4; unk8 = other.unk8;
        unk10 = other.unk10; unk14 = other.unk14; unk18 = other.unk18;
        unk1C = other.unk1C; unk20 = other.unk20; unk24 = other.unk24;
        part.copy(other.part, unkC, other.unkC);
        unk28 = other.unk28; unk2C = other.unk2C;
    }
    return *this;
}



