class GDelegatedFile {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08();
    virtual void unk0C(); virtual void unk10(); virtual void unk14();
    virtual void unk18(); virtual void unk1C(); virtual void unk20();
    virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38();
    virtual void unk3C(); virtual void unk40(); virtual void unk44();
    virtual void unk48();
    int pad04[3];
    GDelegatedFile* delegatedFile;
    void FUN_0041BA30();
};

// Forwards the virtual call to the delegated file.
// FUNCTION: 0x0041BA30
void GDelegatedFile::FUN_0041BA30() {
    delegatedFile->unk48();
}
