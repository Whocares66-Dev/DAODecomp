class GFile {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual bool Close();
};
class GBufferedFile {
public:
    virtual bool Close();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18;
protected:
    void FlushBuffer();
};
// FUNCTION: 0x0041C2C0
bool GBufferedFile::Close() {
    switch (unk18) {
    case 1: unk18 = 0; break;
    case 2: FlushBuffer(); break;
    }
    return unk10->Close();
}
