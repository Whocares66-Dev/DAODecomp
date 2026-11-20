class GFxLineStyle {
public:
    virtual ~GFxLineStyle();
    int unk4;
    int unk8;
    int unkC;
    void FUN_009CFA20(int);
    GFxLineStyle(int);
};

// FUNCTION: 0x009D0170
GFxLineStyle::GFxLineStyle(int value) {
    unkC = 0;
    FUN_009CFA20(value);
}
