struct ScaleformObject {
    int pad0[0x31];
    unsigned short unkC4;
    void FUN_0091FE30(char enabled);
};

// FUNCTION: 0x0091FE30
void ScaleformObject::FUN_0091FE30(char enabled) {
    if (enabled) {
        unkC4 |= 2;
        return;
    }
    unkC4 &= 0xfffd;
}
