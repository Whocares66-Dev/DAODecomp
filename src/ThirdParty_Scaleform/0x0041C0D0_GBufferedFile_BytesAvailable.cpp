class GFile {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual int BytesAvailable();
};
class GBufferedFile {
public:
    virtual int BytesAvailable();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C, unk20, unk24;
};
// FUNCTION: 0x0041C0D0
int GBufferedFile::BytesAvailable() {
    int n = unk10->BytesAvailable();
    switch (unk18) {
    case 1: n += unk20 - unk1C; break;
    case 2: n -= unk1C; if (n < 0) n = 0; break;
    }
    return n;
}
