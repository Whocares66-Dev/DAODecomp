class GFile {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual int Read(void*, int);
};
#pragma pack(push, 4)
class GBufferedFile {
public:
    virtual bool Flush();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    unsigned __int64 unk28;
protected:
    void LoadBuffer();
};
#pragma pack(pop)
// FUNCTION: 0x0041BF00
void GBufferedFile::LoadBuffer() {
    if (unk18 == 1) {
        int n = unk10->Read(unk14, 0x1ff8);
        unk1C = 0;
        n &= (n < 0) - 1;
        unk28 += (unsigned)n;
        unk20 = n;
    }
}

