struct ScaleformObject {
    int pad0[0x31];
    unsigned short unkC4;
    void FUN_0091FE30(char enabled);
};

// FUNCTION: 0x0092A9D0
void ScaleformObject::FUN_0091FE30(char enabled) {
    if (enabled) {
        unkC4 |= 16;
        return;
    }
    unkC4 &= 0xffef;
}
