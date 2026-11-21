struct FUN_009533A0_object {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual int v94();
};
struct FUN_009533A0_param {
    int unk0, unk4;
    float unk8, unkC, unk10, unk14;
    unsigned short unk18;
    char unk1A, unk1B;
};
struct FUN_009533A0_class {
    char pad0[0x9ca];
    char unk9CA;
    char pad9CB[0xab4-0x9cb];
    char unkAB4, unkAB5;
    char padAB6[2];
    FUN_009533A0_object** unkAB8;
    int unkABC;
    char padAC0[0x10];
    unsigned short unkAD0;
    char padAD2[2];
    float unkAD4, unkAD8, unkADC, unkAE0;
    void FUN_00951320(FUN_009533A0_object*, int, int);
    void FUN_009533A0(FUN_009533A0_param*);
};
// Applies the selected entry and its associated parameters.
// FUNCTION: 0x009533A0
void FUN_009533A0_class::FUN_009533A0(FUN_009533A0_param* p) {
    if (p && p->unk1B && unkAB5 && p->unk4 >= 0 && p->unk4 < unkABC) {
        FUN_009533A0_object* obj = unkAB8[p->unk4];
        unkAD0 = p->unk18;
        float a = p->unkC, b = p->unk10, c = p->unk14;
        unkAD4 = p->unk8;
        unkAD8 = a; unkADC = b; unkAE0 = c;
        FUN_00951320(obj, 0, 2);
        if (obj && obj->v94() == 4) { unkAB4 = 0; } else { unkAB4 = 1; }
        unk9CA = 1;
    }
}
