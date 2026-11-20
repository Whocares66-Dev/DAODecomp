class GFileConstants {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual int unk38(int a);
};
class GDelegatedFile {
public:
    char pad0[0x10];
    GFileConstants* unk10;
    int FUN_0041B9E0(int a);
};
// Forwards virtual slot 0x38 to the delegated file.
// FUNCTION: 0x0041B9E0
int GDelegatedFile::FUN_0041B9E0(int a) {
    return unk10->unk38(a);
}



