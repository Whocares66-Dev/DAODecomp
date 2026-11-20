struct GLock { GLock(unsigned int spinCount); };
struct UnknownOwner {
    int unk0;
    int unk4;
    GLock lock;
    int pad0C[4];
    unsigned char unk1C;
    int unk20;
    // FUNCTION: 0x0091D7C0
    UnknownOwner();
};
UnknownOwner::UnknownOwner() : lock(0) { unk4 = 0; unk0 = 0; unk1C = 0; unk20 = 0; }
