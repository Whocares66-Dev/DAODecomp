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
};
class GDelegatedFile {
public:
    char pad0[0x10];
    GFileConstants* unk10;
    void FUN_0041B9C0();
};
// Forwards virtual slot 0x30 to the delegated file.
// FUNCTION: 0x0041B9C0
void GDelegatedFile::FUN_0041B9C0() {
    unk10->unk30();
}
