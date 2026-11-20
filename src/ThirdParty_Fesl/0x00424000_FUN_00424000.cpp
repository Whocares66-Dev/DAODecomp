struct FeslObject {
    int pad0[3];
    unsigned short unk0C;
    void FUN_00424000(unsigned short value);
};

// FUNCTION: 0x00424000
void FeslObject::FUN_00424000(unsigned short value) {
    unk0C = value;
}
