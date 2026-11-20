class GFile {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual int Write(const void*, int); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual __int64 LSeek(__int64, int);
};
#pragma pack(push, 4)
class GBufferedFile {
public:
    virtual bool Flush();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C, unk20, unk24;
    unsigned __int64 unk28;
protected:
    void FlushBuffer();
};
#pragma pack(pop)
// FUNCTION: 0x0041BE90
void GBufferedFile::FlushBuffer() {
    switch (unk18) {
    case 1:
        if (unk20 - unk1C > 0)
            unk28 = unk10->LSeek(unk1C - unk20, 1);
        unk20 = 0;
        unk1C = 0;
        break;
    case 2:
        unk28 += unk10->Write(unk14, unk1C);
        unk1C = 0;
        break;
    }
}
