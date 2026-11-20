class GFILEFile {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual bool vfunction2();
    int pad4[6];
    unsigned int unk1C;
    int FUN_0041C5E0();
};

// Tests the virtual predicate and flag bit 1.
// FUNCTION: 0x0041C5E0
int GFILEFile::FUN_0041C5E0() {
    if (vfunction2() && (unk1C & 2)) return 1;
    return 0;
}
