class GFile {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual int Write(const void*, int); virtual int Read(void*, int); virtual int SkipBytes(int);
};
#pragma pack(push, 4)
class GBufferedFile {
public:
    virtual bool Flush();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C, unk20, unk24;
    __int64 unk28;
    int SkipBytes(int count);
};
#pragma pack(pop)

// FUNCTION: 0x0041C070
int GBufferedFile::SkipBytes(int count) {
    int skipped = 0;
    if (unk18 == 1) {
        skipped = unk20 - unk1C;
        if (skipped >= count)
            skipped = count;
        unk1C += skipped;
        count -= skipped;
    }
    if (count != 0) {
        int n = unk10->SkipBytes(count);
        if (n != -1) {
            skipped += n;
            unk28 += n;
        } else if (skipped <= 0) {
            return -1;
        }
    }
    return skipped;
}
