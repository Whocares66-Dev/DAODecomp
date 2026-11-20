class GLock {
public:
    GLock(unsigned int spinCount);
    int pad0[5];
};

class FUN_004182B0_Class : public GLock {
public:
    int unk14;
    int unk18;
    int unk1C;
    FUN_004182B0_Class();
};

// FUNCTION: 0x004182B0
FUN_004182B0_Class::FUN_004182B0_Class() : GLock(0) {
    unk14 = 0;
    unk1C = 0;
    unk18 = 0;
}
