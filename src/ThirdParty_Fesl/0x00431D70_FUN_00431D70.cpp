class FeslBlob {
public:
    void FUN_004311F0(const FeslBlob& other);
    int pad[0x4a8 / 4];
};
class FeslObject {
public:
    int unk0;
    FeslBlob blob;
    int unk4ac;
    unsigned char unk4b0, unk4b1, unk4b2, unk4b3, unk4b4;
    unsigned char pad4b5[3];
    int unk4b8;
    FeslObject* FUN_00431D70(const FeslObject& other);
};
// FUNCTION: 0x00431D70
FeslObject* FeslObject::FUN_00431D70(const FeslObject& other) {
    unk0 = other.unk0;
    blob.FUN_004311F0(other.blob);
    unk4ac = other.unk4ac;
    unk4b0 = other.unk4b0;
    unk4b1 = other.unk4b1;
    unk4b2 = other.unk4b2;
    unk4b3 = other.unk4b3;
    unk4b4 = other.unk4b4;
    unk4b8 = other.unk4b8;
    return this;
}
